export DYLD_LIBRARY_PATH=$HOME/project/FCCDetectors/install/lib/:$DYLD_LIBRARY_PATH
export ODD_PATH=$HOME/project/acts/thirdparty/OpenDataDetector
export FCCHH_TRACKER_PATH=$HOME/project/FCCDetectors/Detector/DetFCChhBaseline1/compact

python $HOME/project/acts_run/run_fcchh_v3_scripts/python_scripts/full_chain_fcchh_v3.py \
    --output full_chain_output_single_electron_pt1-100_geant4_100000_events \
    --geant4 \
    --no-output-csv \
    --gun-particles 1 \
    --gun-multiplicity 1 \
    --gun-pt-range 1 100 \
    --events 100000 \
    --gun-particle-type 11 

# eElectron = 11
#211 is pion+ 