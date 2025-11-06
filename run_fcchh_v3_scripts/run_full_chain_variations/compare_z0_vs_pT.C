void compare_z0_vs_pT() {
    // Open the ROOT files
    TFile *f_pion = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_pion_pt1-100_geant4_1000_events/performance_fitting_ckf.root");
    TFile *f_muon = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_muon_pt1-100_geant4_500_events/performance_fitting_ckf.root");

    if (!f_pion || f_pion->IsZombie()) {
        std::cerr << "Error: pion file not found or corrupted!" << std::endl;
        return;
    }
    if (!f_muon || f_muon->IsZombie()) {
        std::cerr << "Error: muon file not found or corrupted!" << std::endl;
        return;
    }

    // Get the histograms
    TH2F *h2_pion = (TH2F*)f_pion->Get("res_z0_vs_pT");
    TH2F *h2_muon = (TH2F*)f_muon->Get("res_z0_vs_pT");

    if (!h2_pion || !h2_muon) {
        std::cerr << "Error: could not find res_z0_vs_pT in one or both files!" << std::endl;
        return;
    }

    // Create profiles along X
    TProfile *p_pion = h2_pion->ProfileX("prof_res_z0_vs_pT_pion");
    TProfile *p_muon = h2_muon->ProfileX("prof_res_z0_vs_pT_muon");

    // Style the profiles
    p_pion->SetLineColor(kRed);
    p_pion->SetLineWidth(2);
    p_pion->SetTitle("z_{0} resolution vs p_{T} comparison; p_{T} [GeV]; z_{0} residual [mm]");

    p_muon->SetLineColor(kBlue);
    p_muon->SetLineWidth(2);

    // Draw the pion profile first
    p_pion->Draw("L");
    // Overlay muon profile on top
    p_muon->Draw("L SAME");

    // Add a legend
    auto legend = new TLegend(0.6, 0.75, 0.88, 0.88);
    legend->AddEntry(p_pion, "Single pion", "l");
    legend->AddEntry(p_muon, "Single muon", "l");
    legend->Draw();

    // Optional: grid + improved visual
    gPad->SetGrid();
}
