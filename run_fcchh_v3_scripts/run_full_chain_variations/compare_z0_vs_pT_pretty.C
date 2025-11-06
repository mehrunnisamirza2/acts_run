void compare_z0_vs_pT_pretty() {
    // --- Open files ---
    TFile *f_muon = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_muon_pt1-100_geant4_500_events/performance_fitting_ckf.root");
    TFile *f_pion = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_pion_pt1-100_geant4_1000_events/performance_fitting_ckf.root");

    if (!f_muon || !f_pion) {
        std::cerr << "Error: could not open one or both files!" << std::endl;
        return;
    }

    // --- Get histograms ---
    TH2F *h2_muon = (TH2F*)f_muon->Get("res_z0_vs_pT");
    TH2F *h2_pion = (TH2F*)f_pion->Get("res_z0_vs_pT");

    if (!h2_muon || !h2_pion) {
        std::cerr << "Error: missing res_z0_vs_pT in one or both files!" << std::endl;
        return;
    }

    // --- Create profiles ---
    TProfile *p_muon = h2_muon->ProfileX("prof_muon");
    TProfile *p_pion = h2_pion->ProfileX("prof_pion");

    // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "z0 resolution vs pT", 800, 600);
    // c1->SetGrid(0, 0); // no grid
    // c1->SetTickx(0);   // no x-axis ticks
    // c1->SetTicky(0);   // no y-axis ticks

    // --- Global style ---
    gStyle->SetOptStat(0);
    gStyle->SetTitleFontSize(0.035);
    gStyle->SetLabelSize(0.04, "XY");
    gStyle->SetTitleSize(0.05, "XY");
    gStyle->SetTitleOffset(1.3, "Y");  // move y-axis label further away
    gStyle->SetTitleOffset(1.3, "X");  // move x-axis label further down
    gStyle->SetLegendBorderSize(0);
    gStyle->SetLegendTextSize(0.035);
    gStyle->SetPadLeftMargin(0.18);
    gStyle->SetPadRightMargin(0.04);
    gStyle->SetPadBottomMargin(0.16);  // extra space for x-axis label
    gStyle->SetPadTopMargin(0.08);     // extra space for title

    // --- Style profiles ---
    p_muon->SetLineColor(kRed + 1);
    p_muon->SetLineWidth(2);
    p_muon->SetMarkerColor(kRed + 1);
    p_muon->SetMarkerStyle(20);
    p_muon->SetMarkerSize(0.7);

    p_pion->SetLineColor(kAzure + 1);
    p_pion->SetLineWidth(2);
    p_pion->SetMarkerColor(kAzure + 1);
    p_pion->SetMarkerStyle(21);
    p_pion->SetMarkerSize(0.7);

    // --- Axis titles ---
    p_muon->SetTitle("Resolution of z_{0} over p_{T};p_{T} [GeV];#sigma_{z_{0}} [mm]");

    // --- Draw ---
    p_muon->Draw("E1");
    p_pion->Draw("E1 SAME");

    // --- Legend (bottom-right corner, smaller & inside plot) ---
    auto legend = new TLegend(0.67, 0.2, 0.82, 0.3);
    legend->SetTextSize(0.032);
    legend->SetFillStyle(0); // transparent background
    legend->AddEntry(p_muon, "single #mu with 1-100 GeV", "lp");
    legend->AddEntry(p_pion, "single #pi with 1-100 GeV", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_z0_vs_pT_pretty.pdf");
}
