import os
import sys
import math
from pathlib import Path
from typing import Optional
import acts
import acts.examples
from acts.examples import (
    ObjTrackingGeometryWriter, 
    WhiteBoard, 
    AlgorithmContext)

def getOpenDataDetectorDirectory():
    odd_dir = os.environ.get("ODD_PATH")
    if odd_dir is None:
        raise RuntimeError("ODD_PATH environment variable not set")
    odd_dir = Path(odd_dir)
    return odd_dir


def getFCChhTracker_Directory():
    fcchh_tracker_dir = os.environ.get("FCCHH_TRACKER_PATH")
    if fcchh_tracker_dir is None:
        raise RuntimeError("FCCHH_TRACKER_PATH environment variable not set")
    fcchh_tracker_dir = Path(fcchh_tracker_dir)
    return fcchh_tracker_dir


def getFCChhTracker(
    mdecorator=None,
    fcchh_tracker_dir: Optional[Path] = None,
    logLevel=acts.logging.VERBOSE,
):
    """This function sets up the open data detector. Requires DD4hep.
    Parameters
    ----------
    mdecorator: Material Decorator, take RootMaterialDecorator if non is given
    odd_dir: if not given, try to get via ODD_PATH environment variable
    logLevel: logging level
    """
    import acts.examples.dd4hep

    customLogLevel = acts.examples.defaultLogging(logLevel=logLevel)

    if fcchh_tracker_dir is None:
        fcchh_tracker_dir = getFCChhTracker_Directory()
    if not fcchh_tracker_dir.exists():
        raise RuntimeError(f"FCChhTracker not found at {fcchh_tracker_dir}")

    fcchh_tracker_xml = fcchh_tracker_dir / "FCChh_TrackerOnly_v4.xml"
    if not fcchh_tracker_xml.exists():
        raise RuntimeError(f"FCChh_TrackerOnly_v4.xml not found at {fcchh_tracker_xml}")

    env_vars = []
    map_name = "libDetFCChhTrackerTkLayout.components"  ##double check #or use libDetTrackerSimple.components
    lib_name = None  
    if sys.platform == "linux":
        env_vars = ["LD_LIBRARY_PATH"]
        lib_name = "libDetFCChhTrackerTkLayout.so"
    elif sys.platform == "darwin":
        env_vars = ["DYLD_LIBRARY_PATH", "DD4HEP_LIBRARY_PATH"]
        lib_name = "libDetFCChhTrackerTkLayout.dylib"

    if lib_name is not None and len(env_vars) > 0:
        found = False
        for env_var in env_vars:
            for lib_dir in os.environ.get(env_var, "").split(":"):
                lib_dir = Path(lib_dir)
                if (lib_dir / map_name).exists() and (lib_dir / lib_name).exists():
                    found = True
                    break
        if not found:
            msg = (
                "Unable to find FCChhTracker factory library. "
                f"You might need to point {'/'.join(env_vars)} to install location"
            )
            raise RuntimeError(msg)

    volumeRadiusCutsMap = {                    #change later
        28: [850.0],  # LStrip negative z
        30: [850.0],  # LStrip positive z
        23: [400.0, 550.0],  # SStrip negative z
        25: [400.0, 550.0],  # SStrip positive z
        16: [100.0],  # Pixels negative z
        18: [100.0],  # Pixels positive z
    }

    def geoid_hook(geoid, surface):
        gctx = acts.GeometryContext()
        if geoid.volume() in volumeRadiusCutsMap:
            r = math.sqrt(surface.center(gctx)[0] ** 2 + surface.center(gctx)[1] ** 2)

            geoid.setExtra(1)
            for cut in volumeRadiusCutsMap[geoid.volume()]:
                if r > cut:
                    geoid.setExtra(geoid.extra() + 1)

        return geoid

    if mdecorator is None:
        mdecorator = acts.examples.RootMaterialDecorator(
            fileName=str(odd_dir / "data/odd-material-maps.root"),  ##cchange later
            level=customLogLevel(minLevel=acts.logging.VERBOSE),
        )

    dd4hepConfig = acts.examples.dd4hep.DD4hepDetector.Config(
        xmlFileNames=[str(fcchh_tracker_xml)],
        name="FCChhTracker",
        logLevel=acts.logging.VERBOSE,
        dd4hepLogLevel=acts.logging.VERBOSE,
        geometryIdentifierHook=acts.GeometryIdentifierHook(geoid_hook),  #replaced None with this
        materialDecorator=None, 
    )
   
    detector = acts.examples.dd4hep.DD4hepDetector(dd4hepConfig)
    return detector  

odd_dir = getOpenDataDetectorDirectory()
# print(odd_dir)
# getFCChhTracker_Directory()
FCC_detector = getFCChhTracker() 
trackingGeometry = FCC_detector.trackingGeometry()

print('got detector!!!')

outputDir = ""

# folder_name = 'FCC_obj'
folder_name = 'FCC_v4_obj'

os.makedirs(os.path.join(outputDir, folder_name), exist_ok=True)

ialg = 0
ievt = 0
eventStore = WhiteBoard(name=f"EventStore#{ievt}", level=acts.logging.VERBOSE)
context = AlgorithmContext(ialg, ievt, eventStore)



writer = ObjTrackingGeometryWriter(level=acts.logging.VERBOSE, outputDir=os.path.join(outputDir, folder_name))
print(f"Writing tracking geometry to {os.path.join(outputDir, folder_name)}")
writer.write(context, trackingGeometry)


# success = writer.write(context, trackingGeometry)

# if success:
#     print("Tracking geometry successfully written.")
# else:
#     print("Error: writer.write() did not write any files.")

# print("Tracking geometry type:", type(trackingGeometry))
# print("Tracking geometry details:", trackingGeometry)


# writer.write(context, trackingGeometry)
# print("successfully written")
# getFCChhTracker() 

