void compare_track_eff_vs_eta_ttbar_pu() {
    // --- Open files ---
    TFile *pu_500 = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_ttbar_geant4_pu_500/performance_finding_ckf.root");
    TFile *pu_200 = TFile::Open("/Users/mehrunnisamirza/project/acts_run/run_fcchh_v3_scripts/output/full_chain_output_ttbar_geant4/performance_finding_ckf.root");

    if (!pu_500 || !pu_200) {
        std::cerr << "Error: could not open one or more files!" << std::endl;
        return;
    }

    // --- Get TEfficiency objects ---
    TEfficiency *eff_500 = (TEfficiency*)pu_500->Get("trackeff_vs_eta");
    TEfficiency *eff_200 = (TEfficiency*)pu_200->Get("trackeff_vs_eta");

    if (!eff_500 || !eff_200) {
        std::cerr << "Error: missing 'trackeff_vs_eta' in one or more files!" << std::endl;
        return;
    }

    if (!eff_500->IsZombie() && !eff_500->GetPassedHistogram()) std::cerr << "PU 500 invalid\n";
    if (!eff_200->IsZombie() && !eff_200->GetPassedHistogram()) std::cerr << "PU 200 invalid\n";

    // --- Create canvas ---
    TCanvas *c1 = new TCanvas("c1", "Track Efficiency vs eta", 800, 600);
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
    eff_500->SetLineColor(kRed + 1);
    eff_500->SetLineWidth(1);
    eff_500->SetMarkerColor(kRed + 1);
    eff_500->SetMarkerStyle(20);
    eff_500->SetMarkerSize(0.2);

    eff_200->SetLineColor(kAzure + 1);
    eff_200->SetLineWidth(1);
    eff_200->SetMarkerColor(kAzure + 1);
    eff_200->SetMarkerStyle(20);
    eff_200->SetMarkerSize(0.2);

    // --- Create TGraphAsymmErrors from histograms ---
    TGraphAsymmErrors *g_500 = new TGraphAsymmErrors(eff_500->GetPassedHistogram(), eff_500->GetTotalHistogram());
    TGraphAsymmErrors *g_200 = nullptr;
    if (eff_200 && !eff_200->IsZombie() && eff_200->GetPassedHistogram() && eff_200->GetTotalHistogram())
        g_200 = new TGraphAsymmErrors(eff_200->GetPassedHistogram(), eff_200->GetTotalHistogram());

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
    update_range(g_500);
    update_range(g_200);
    ymin = std::max(0.0, ymin - 0.05);
    ymax = std::min(1.0, ymax + 0.05);

    g_500->SetMinimum(ymin);
    g_500->SetMaximum(ymax);

    // --- Axis titles ---
    g_500->SetTitle("Tracking Efficiency against #eta for t#bar{t} events (CKF);#eta;Efficiency");
    g_500->GetXaxis()->CenterTitle();
    g_500->GetYaxis()->CenterTitle();
    
    g_500->GetXaxis()->SetTickLength(0);
    g_500->GetYaxis()->SetTickLength(0);


    // --- Draw graphs ---
    g_500->SetLineColor(kRed + 1);
    g_500->SetMarkerColor(kRed + 1);
    g_500->SetMarkerStyle(20);
    g_500->SetMarkerSize(0.2);
    g_500->Draw("AP");

    if (g_200) {
        g_200->SetLineColor(kAzure + 1);
        g_200->SetMarkerColor(kAzure + 1);
        g_200->SetMarkerStyle(21);
        g_200->SetMarkerSize(0.2);
        g_200->Draw("P SAME");
    }

    // --- Legend ---
    auto legend = new TLegend(0.82, 0.15, 0.95, 0.3);  // bottom-right

    legend->SetTextSize(0.032);
    legend->SetFillStyle(0);
    legend->AddEntry(eff_500, "pileup 500", "lp");
    legend->AddEntry(eff_200, "pileup 200", "lp");
    legend->Draw();

    // --- Save as PDF ---
    c1->SaveAs("compare_trackeff_vs_eta_ttbar_pu.pdf");
}
