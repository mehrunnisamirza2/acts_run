void overlay() {
    gStyle->SetOptStat(0);  // Disable the stats box

    TFile *f1 = TFile::Open("../output/material_validation_core_output/fcchh_val.root");
    TTree *t1 = (TTree*)f1->Get("material-tracks");

    TFile *f2 = TFile::Open("../output/material_recording_output/geant4_material_tracks.root");
    TTree *t2 = (TTree*)f2->Get("material-tracks");

    t1->Draw("t_X0:v_eta >> h1(100, -5, 5)", "", "prof");
    TProfile *h1 = (TProfile*)gDirectory->Get("h1");
    h1->SetLineColor(kBlue);
    h1->SetLineWidth(2);
    h1->SetStats(0);  // Extra protection (optional)

    t2->Draw("t_X0:v_eta >> h2(100, -5, 5)", "", "prof");
    TProfile *h2 = (TProfile*)gDirectory->Get("h2");
    h2->SetLineColor(kRed);
    h2->SetLineWidth(2);
    h2->SetStats(0);  // Extra protection (optional)

    TCanvas *c1 = new TCanvas("c1", "Overlay", 800, 600);

    // Set the Y-axis range to prevent truncation
    Double_t maxY = std::max(h1->GetMaximum(), h2->GetMaximum());
    h1->GetYaxis()->SetRangeUser(0, maxY * 1.1); // Add a little padding to the top

    h1->GetXaxis()->SetTitle("#eta");
    h1->GetYaxis()->SetTitle("Radiation Length [X_{0}]");

    h1->Draw();
    h2->Draw("SAME");

    // Add legend
    auto legend = new TLegend(0.7, 0.15, 0.9, 0.3);
    legend->AddEntry(h1, "Mapped Material Tracks", "l");
    legend->AddEntry(h2, "Geant4 Material Tracks", "l");
    legend->SetTextSize(0.02); // Change text size (default is usually 0.03
    legend->Draw();
}
