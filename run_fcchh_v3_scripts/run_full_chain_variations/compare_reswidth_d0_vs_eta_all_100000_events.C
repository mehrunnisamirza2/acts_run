void compare_reswidth_d0_vs_eta_all_100000_events() {
    // --- Open files ---
    TFile *f_muon = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_muon_pt1-100_geant4_100000_events/performance_fitting_ckf.root");
    TFile *f_pion = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_pion_pt1-100_geant4_100000_events/performance_fitting_ckf.root");
    TFile *f_elec = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_electron_pt1-100_geant4_100000_events/performance_fitting_ckf.root");

    // --- Safety checks ---
    if (!f_muon || !f_pion) {
        std::cerr << "Error: could not open one or more files!" << std::endl;
        return;
    }

    // --- Get histograms ---
    TH1F *h_muon = (TH1F*)f_muon->Get("reswidth_d0_vs_eta");
    TH1F *h_pion = (TH1F*)f_pion->Get("reswidth_d0_vs_eta");
    TH1F *h_elec = (TH1F*)f_elec->Get("reswidth_d0_vs_eta");

    if (!h_muon || !h_pion) {
        std::cerr << "Error: missing reswidth_d0_vs_eta in one or more files!" << std::endl;
        return;
    }

    // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "d0 resolution width vs eta", 800, 600);

    // --- Remove ticks from outer frame ---
    c1->SetTickx(0);
    c1->SetTicky(0);

    // --- Global style ---
    gStyle->SetOptStat(0);
    gStyle->SetTitleFontSize(0.035);
    gStyle->SetLabelSize(0.04, "XY");
    gStyle->SetTitleSize(0.04, "XY");
    gStyle->SetTitleOffset(1.3, "Y");
    gStyle->SetTitleOffset(1.7, "X");
    gStyle->SetLegendBorderSize(0);
    gStyle->SetLegendTextSize(0.025);
    gStyle->SetPadLeftMargin(0.18);
    gStyle->SetPadRightMargin(0.04);
    gStyle->SetPadBottomMargin(0.16);
    gStyle->SetPadTopMargin(0.08);

    // --- Style histograms ---
    h_muon->SetLineColor(kRed + 1);
    h_muon->SetLineWidth(1);
    h_muon->SetMarkerColor(kRed + 1);
    h_muon->SetMarkerStyle(20);
    h_muon->SetMarkerSize(0.2);

    h_pion->SetLineColor(kAzure + 1);
    h_pion->SetLineWidth(1);
    h_pion->SetMarkerColor(kAzure + 1);
    h_pion->SetMarkerStyle(20);
    h_pion->SetMarkerSize(0.2);

    h_elec->SetLineColor(kGreen + 2);
    h_elec->SetLineWidth(1);
    h_elec->SetMarkerColor(kGreen + 2);
    h_elec->SetMarkerStyle(20);
    h_elec->SetMarkerSize(0.2);

    // --- Axis titles & formatting ---
    // h_muon->SetTitle("Resolution width of d_{0} against eta (CKF);eta;#sigma_{d_{0}} [mm]");
    h_muon->SetTitle("Resolution width of d_{0} against #eta (CKF);#eta;#sigma_{d_{0}} [mm]");


    h_muon->GetXaxis()->CenterTitle(true);
    h_muon->GetYaxis()->CenterTitle(true);

    h_muon->GetXaxis()->SetTitleSize(0.04);
    h_muon->GetYaxis()->SetTitleSize(0.04);

    h_muon->GetXaxis()->SetLabelSize(0.04);
    h_muon->GetYaxis()->SetLabelSize(0.04);

    h_muon->GetXaxis()->SetTitleOffset(1.6);
    h_muon->GetYaxis()->SetTitleOffset(1.8);

    // --- Draw ---
    h_muon->Draw("E1");
    h_pion->Draw("E1 SAME");
    h_elec->Draw("E1 SAME");

    // --- Center the title ---
    gPad->Update();
    TPaveText *pt = (TPaveText*)gPad->GetPrimitive("title");
    if (pt) {
        pt->SetTextAlign(22); // center
        pt->SetX1NDC(0.2);
        pt->SetX2NDC(0.9);
    }

    // --- Remove axis ticks ---
    h_muon->GetXaxis()->SetTickLength(0);
    h_muon->GetYaxis()->SetTickLength(0);

    // --- Legend ---
    auto legend = new TLegend(0.69, 0.3, 0.83, 0.4);
    legend->SetTextSize(0.032);
    legend->SetFillStyle(0);
    legend->AddEntry(h_muon, "single #mu with 1-100 GeV", "lp");
    legend->AddEntry(h_pion, "single #pi with 1-100 GeV", "lp");
    legend->AddEntry(h_elec, "single e with 1-100 GeV", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_reswidth_d0_vs_eta_pretty_all_100000_events_ckf.pdf");
}
