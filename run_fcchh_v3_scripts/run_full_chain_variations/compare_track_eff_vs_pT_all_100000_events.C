void compare_track_eff_vs_pT_all_100000_events() {
    // --- Open files ---
    TFile *f_muon = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_muon_pt1-100_geant4_100000_events/performance_finding_ckf.root");
    TFile *f_pion = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_pion_pt1-100_geant4_100000_events/performance_finding_ckf.root");
    TFile *f_elec = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_single_electron_pt1-100_geant4_100000_events/performance_finding_ckf.root");

    if (!f_muon || !f_pion || !f_elec) {
        std::cerr << "Error: could not open one or more files!" << std::endl;
        return;
    }

    // --- Get TEfficiency objects ---
    TEfficiency *eff_muon = (TEfficiency*)f_muon->Get("trackeff_vs_pT");
    TEfficiency *eff_pion = (TEfficiency*)f_pion->Get("trackeff_vs_pT");
    TEfficiency *eff_elec = (TEfficiency*)f_elec->Get("trackeff_vs_pT");

    if (!eff_muon || !eff_pion || !eff_elec) {
        std::cerr << "Error: missing 'trackeff_vs_pT' in one or more files!" << std::endl;
        return;
    }

    if (!eff_muon->IsZombie() && !eff_muon->GetPassedHistogram()) std::cerr << "Muon invalid\n";
    if (!eff_pion->IsZombie() && !eff_pion->GetPassedHistogram()) std::cerr << "Pion invalid\n";
    if (!eff_elec->IsZombie() && !eff_elec->GetPassedHistogram()) std::cerr << "Elec invalid\n";

    // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "Track Effiency vs pT", 800, 600);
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

    // --- Style TEfficiency objects ---
    eff_muon->SetLineColor(kRed + 1);
    eff_muon->SetLineWidth(1);
    eff_muon->SetMarkerColor(kRed + 1);
    eff_muon->SetMarkerStyle(20);
    eff_muon->SetMarkerSize(0.2);

    eff_pion->SetLineColor(kAzure + 1);
    eff_pion->SetLineWidth(1);
    eff_pion->SetMarkerColor(kAzure + 1);
    eff_pion->SetMarkerStyle(20);
    eff_pion->SetMarkerSize(0.2);

    eff_elec->SetLineColor(kGreen + 2);
    eff_elec->SetLineWidth(1);
    eff_elec->SetMarkerColor(kGreen + 2);
    eff_elec->SetMarkerStyle(20);
    eff_elec->SetMarkerSize(0.2);

    eff_muon->SetTitle("Tracking Efficiency against #pT (CKF);#pT;Efficiency");

    // --- Safely create TGraphAsymmErrors from histograms ---
    TGraphAsymmErrors *g_muon = new TGraphAsymmErrors(eff_muon->GetPassedHistogram(), eff_muon->GetTotalHistogram());
    TGraphAsymmErrors *g_pion = nullptr;
    TGraphAsymmErrors *g_elec = nullptr;

    if (eff_pion && !eff_pion->IsZombie() && eff_pion->GetPassedHistogram() && eff_pion->GetTotalHistogram())
        g_pion = new TGraphAsymmErrors(eff_pion->GetPassedHistogram(), eff_pion->GetTotalHistogram());

    if (eff_elec && !eff_elec->IsZombie() && eff_elec->GetPassedHistogram() && eff_elec->GetTotalHistogram())
        g_elec = new TGraphAsymmErrors(eff_elec->GetPassedHistogram(), eff_elec->GetTotalHistogram());

    // --- Determine combined y-axis range ---
    double ymin = 1.0, ymax = 0.0;
    auto update_range = [&](TGraphAsymmErrors* g) {
        if (!g) return;
        for (int i = 0; i < g->GetN(); ++i) {
            double x, y;
            g->GetPoint(i, x, y);
            if (y < ymin) ymin = y;
            if (y > ymax) ymax = y;
        }
    };

    update_range(g_muon);
    update_range(g_pion);
    update_range(g_elec);

    ymin = std::max(0.0, ymin - 0.05);
    ymax = std::min(1.0, ymax + 0.05);

    g_muon->SetMinimum(ymin);
    g_muon->SetMaximum(ymax);

    g_muon->GetXaxis()->CenterTitle();  // Center the X-axis title
    g_muon->GetYaxis()->CenterTitle();  // Center the Y-axis title
    
    g_muon->GetXaxis()->SetTickLength(0);
    g_muon->GetYaxis()->SetTickLength(0);
    // --- Draw graphs ---
    g_muon->SetLineColor(kRed + 1);
    g_muon->SetMarkerColor(kRed + 1);
    g_muon->SetMarkerStyle(20);
    g_muon->SetMarkerSize(0.2);
    g_muon->SetTitle("Tracking Efficiency against p_{T} (CKF);p_{T} [GeV];Efficiency");
    g_muon->Draw("AP");

    if (g_pion) {
        g_pion->SetLineColor(kAzure + 1);
        g_pion->SetMarkerColor(kAzure + 1);
        g_pion->SetMarkerStyle(20);
        g_pion->SetMarkerSize(0.2);
        g_pion->Draw("P SAME");
    }

    if (g_elec) {
        g_elec->SetLineColor(kGreen + 2);
        g_elec->SetMarkerColor(kGreen + 2);
        g_elec->SetMarkerStyle(20);
        g_elec->SetMarkerSize(0.2);
        g_elec->Draw("P SAME");
    }

    // --- Center the title ---
    gPad->Update();
    TPaveText *pt = (TPaveText*)gPad->GetPrimitive("title");
    if (pt) {
        pt->SetTextAlign(22);
        pt->SetX1NDC(0.2);
        pt->SetX2NDC(0.9);
    }

    // --- Legend ---
    auto legend = new TLegend(0.39, 0.3, 0.63, 0.4);
    legend->SetTextSize(0.032);
    legend->SetFillStyle(0);
    legend->AddEntry(eff_muon, "single #mu with 1-100 GeV", "lp");
    legend->AddEntry(eff_pion, "single #pi with 1-100 GeV", "lp");
    legend->AddEntry(eff_elec, "single e with 1-100 GeV", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_trackeff_vs_pT_pretty_all_100000_events_ckf.pdf");
}
