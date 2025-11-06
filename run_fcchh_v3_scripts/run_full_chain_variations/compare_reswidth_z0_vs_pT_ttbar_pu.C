void compare_reswidth_z0_vs_pT_ttbar_pu() {
 // --- Open files ---
    TFile *pu_500 = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_ttbar_geant4_pu_500/performance_fitting_ckf.root");
    TFile *pu_200 = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_ttbar_geant4/performance_fitting_ckf.root");

     // --- Safety checks ---
    if (!pu_500 || !pu_200) {
        std::cerr << "Error: could not open one or more files!" << std::endl;
        return;
    }

    // --- Get histograms ---
    TH1F *h_pu_500 = (TH1F*)pu_500->Get("reswidth_z0_vs_pT");
    TH1F *h_pu_200 = (TH1F*)pu_200->Get("reswidth_z0_vs_pT");

    if (!h_pu_500 || !h_pu_500) {
        std::cerr << "Error: missing reswidth_z0_vs_pT in one or more files!" << std::endl;
        return;
    }

     // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "z0 resolution width vs pT for t#bar{t} events", 800, 600);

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
    h_pu_500->SetLineColor(kRed + 1);
    h_pu_500->SetLineWidth(1);
    h_pu_500->SetMarkerColor(kRed + 1);
    h_pu_500->SetMarkerStyle(20);
    h_pu_500->SetMarkerSize(0.2);

    h_pu_200->SetLineColor(kAzure + 1);
    h_pu_200->SetLineWidth(1);
    h_pu_200->SetMarkerColor(kAzure + 1);
    h_pu_200->SetMarkerStyle(20);
    h_pu_200->SetMarkerSize(0.2);

    // --- Axis titles & formatting ---
    // h_pu_500->SetTitle("Resolution width of d_{0} against pT (CKF);pT;#sigma_{d_{0}} [mm]");
    h_pu_500->SetTitle("Resolution width of z_{0} against p_{T} [GeV] (CKF) for t#bar{t} events ;p_{T} [GeV];#sigma_{z_{0}} [mm]");


    h_pu_500->GetXaxis()->CenterTitle(true);
    h_pu_500->GetYaxis()->CenterTitle(true);

    h_pu_500->GetXaxis()->SetTitleSize(0.04);
    h_pu_500->GetYaxis()->SetTitleSize(0.04);

    h_pu_500->GetXaxis()->SetLabelSize(0.04);
    h_pu_500->GetYaxis()->SetLabelSize(0.04);

    h_pu_500->GetXaxis()->SetTitleOffset(1.6);
    h_pu_500->GetYaxis()->SetTitleOffset(1.8);

    // --- Draw ---
    h_pu_500->Draw("E1");
    h_pu_200->Draw("E1 SAME");


    // --- Center the title ---
    gPad->Update();
    TPaveText *pt = (TPaveText*)gPad->GetPrimitive("title");
    if (pt) {
        pt->SetTextAlign(22); // center
        pt->SetX1NDC(0.2);
        pt->SetX2NDC(0.9);
    }

    // --- Remove axis ticks ---
    h_pu_500->GetXaxis()->SetTickLength(0);
    h_pu_500->GetYaxis()->SetTickLength(0);

    // --- Legend ---
    auto legend = new TLegend(0.89, 0.69, 0.74, 0.8);
    legend->SetTextSize(0.032);
    legend->SetFillStyle(0);
    legend->AddEntry(h_pu_500, "pileup 500", "lp");
    legend->AddEntry(h_pu_200, "puleup 200", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_reswidth_z0_vs_pT_ttbar_PU_ckf.pdf");
}