void compare_z0_vs_pT_pretty_all_4000_events() {
    // --- Open files ---
    TFile *f_muon = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_muon_pt1-100_geant4_4000_events/performance_fitting_ckf.root");
    TFile *f_pion = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_pion_pt1-100_geant4_4000_events/performance_fitting_ckf.root");
    // TFile *f_elec = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_electron_pt1-100_geant4_4000_events/performance_fitting_ckf.root");

    // if (!f_muon || !f_pion || !f_elec) {
    //     std::cerr << "Error: could not open one or more files!" << std::endl;
    //     return;
    // }

     if (!f_muon || !f_pion) {
        std::cerr << "Error: could not open one or more files!" << std::endl;
        return;
    }

    // --- Get histograms ---
    TH2F *h2_muon = (TH2F*)f_muon->Get("res_z0_vs_pT");
    TH2F *h2_pion = (TH2F*)f_pion->Get("res_z0_vs_pT");
    // TH2F *h2_elec = (TH2F*)f_elec->Get("res_z0_vs_pT");

    // if (!h2_muon || !h2_pion || !h2_elec) {
    //     std::cerr << "Error: missing res_z0_vs_pT in one or more files!" << std::endl;
    //     return;
    // }
     if (!h2_muon || !h2_pion) {
        std::cerr << "Error: missing res_z0_vs_pT in one or more files!" << std::endl;
        return;
    }

    // --- Create profiles ---
    TProfile *p_muon = h2_muon->ProfileX("prof_muon");
    TProfile *p_pion = h2_pion->ProfileX("prof_pion");
    // TProfile *p_elec = h2_elec->ProfileX("prof_elec");

    // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "z0 resolution vs pT", 800, 600);

    // --- Remove all ticks ---
    c1->SetTickx(0);
    c1->SetTicky(0);
    // c1->SetFrameLineWidth(0); // removes tick marks at the frame edges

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

    // --- Style profiles ---
    p_muon->SetLineColor(kRed + 1);
    p_muon->SetLineWidth(1);
    p_muon->SetMarkerColor(kRed + 1);
    p_muon->SetMarkerStyle(20);
    p_muon->SetMarkerSize(0.4);

    p_pion->SetLineColor(kAzure + 1);
    p_pion->SetLineWidth(1);
    p_pion->SetMarkerColor(kAzure + 1);
    p_pion->SetMarkerStyle(21);
    p_pion->SetMarkerSize(0.4);

    // p_elec->SetLineColor(kGreen + 2);
    // p_elec->SetLineWidth(2);
    // p_elec->SetMarkerColor(kGreen + 2);
    // p_elec->SetMarkerStyle(22);
    // p_elec->SetMarkerSize(0.7);

    // --- Axis titles ---
   // --- Axis titles & label formatting ---
    p_muon->SetTitle("Resolution of z_{0} against p_{T} (CKF);p_{T} [GeV];#sigma_{z_{0}} [mm]");

    p_muon->GetXaxis()->CenterTitle(true);
    p_muon->GetYaxis()->CenterTitle(true);

    p_muon->GetXaxis()->SetTitleSize(0.04);
    p_muon->GetYaxis()->SetTitleSize(0.04);

    p_muon->GetXaxis()->SetLabelSize(0.04);
    p_muon->GetYaxis()->SetLabelSize(0.04);

    p_muon->GetXaxis()->SetTitleOffset(1.6);
    p_muon->GetYaxis()->SetTitleOffset(1.8);


    // --- Draw ---
    p_muon->Draw("E1");
    p_pion->Draw("E1 SAME");
    // p_elec->Draw("E1 SAME");
    
    gPad->Update();
    TPaveText *pt = (TPaveText*)gPad->GetPrimitive("title");
    if (pt) {
    pt->SetTextAlign(22);
    pt->SetX1NDC(0.2);
    pt->SetX2NDC(0.9);
    }

    // --- Remove ticks from drawn axes ---
    p_muon->GetXaxis()->SetTickLength(0);
    p_muon->GetYaxis()->SetTickLength(0);

    // --- Legend ---
    auto legend = new TLegend(0.69, 0.8, 0.83, 0.9);
    legend->SetTextSize(0.032);
    legend->SetFillStyle(0);
    legend->AddEntry(p_muon, "single #mu with 1-100 GeV", "lp");
    legend->AddEntry(p_pion, "single #pi with 1-100 GeV", "lp");
    // legend->AddEntry(p_elec, "single e with 1-100 GeV", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_z0_vs_pT_pretty_all_4000_events_ckf.pdf");
}
