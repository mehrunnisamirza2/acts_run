void overlay_error() {
    gStyle->SetOptStat(0);  // Disable stats box

    // Open input files and trees
    TFile *f1 = TFile::Open("../output/material_validation_core_output/fcchh_val.root");
    TTree *t1 = (TTree*)f1->Get("material-tracks");

    TFile *f2 = TFile::Open("../output/material_recording_output/geant4_material_tracks.root");
    TTree *t2 = (TTree*)f2->Get("material-tracks");

    // Draw profiles into histograms
    t1->Draw("t_X0:v_eta >> h1(100, -5, 5)", "", "prof");
    TProfile *h1 = (TProfile*)gDirectory->Get("h1");
    h1->SetLineColor(kBlue);
    h1->SetLineWidth(2);

    t2->Draw("t_X0:v_eta >> h2(100, -5, 5)", "", "prof");
    TProfile *h2 = (TProfile*)gDirectory->Get("h2");
    h2->SetLineColor(kRed);
    h2->SetLineWidth(2);

    // Create canvas and custom pads
    TCanvas *c1 = new TCanvas("c1", "Overlay with Ratio", 800, 600);
    TPad *pad1 = new TPad("pad1", "Top pad", 0, 0.3, 1, 1);
    TPad *pad2 = new TPad("pad2", "Bottom pad", 0, 0.05, 1, 0.3);
    pad1->SetBottomMargin(0.02);
    pad2->SetTopMargin(0.02);
    pad2->SetBottomMargin(0.35); // leave room for x-axis title
    pad1->Draw();
    pad2->Draw();

    // Draw top plot
    pad1->cd();
    Double_t maxY = std::max(h1->GetMaximum(), h2->GetMaximum());
    h1->GetYaxis()->SetRangeUser(0, maxY * 1.1);
    h1->GetXaxis()->SetLabelSize(0); // Hide x-axis labels
    h1->GetYaxis()->SetTitle("Radiation Length [X_{0}]");
    h1->GetYaxis()->SetTitleSize(0.05);
    h1->GetYaxis()->SetTitleOffset(0.9);
    h1->SetTitle("");
    h1->Draw();
    h2->Draw("SAME");

    // Legend in bottom-right
    // auto legend = new TLegend(0.65, 0.15, 0.88, 0.3);
    auto legend = new TLegend(0.60, 0.12, 0.89, 0.31);
    legend->AddEntry(h1, "Mapped Material Tracks", "l");
    legend->AddEntry(h2, "Geant4 Material Tracks", "l");
    legend->SetTextSize(0.035);
    legend->Draw();

    // Compute percentage error
    TH1D *h_error = new TH1D("h_error", "", 100, -5, 5);
    for (int i = 1; i <= h1->GetNbinsX(); ++i) {
        double v1 = h1->GetBinContent(i);
        double v2 = h2->GetBinContent(i);
        if (v1 != 0)
            h_error->SetBinContent(i, fabs(v1 - v2) / v1 * 100);
    }

    // Draw ratio plot
    pad2->cd();
    h_error->SetLineColor(kGreen + 2);
    h_error->SetLineWidth(2);
    h_error->GetYaxis()->SetTitle("Error [%]");
    h_error->GetYaxis()->SetTitleSize(0.11);
    h_error->GetYaxis()->SetTitleOffset(0.4);  // Pull y-label down
    h_error->GetYaxis()->SetLabelSize(0.09);
    h_error->GetXaxis()->SetTitle("#eta");
    h_error->GetXaxis()->SetTitleSize(0.11);
    h_error->GetXaxis()->SetLabelSize(0.09);
    h_error->Draw("hist");
}
