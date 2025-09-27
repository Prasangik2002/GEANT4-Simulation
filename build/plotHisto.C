{
  gROOT->Reset();
  // Open ROOT file
  TFile f("NeutronSource.root");
  // Create a canvas with 2 pads side by side
  TCanvas* c1 = new TCanvas("c1", "Histograms", 1200, 600);
  c1->Divide(2, 1);  // 2 columns, 1 row
 //Load and normalize histogram 6
  TH1D* hist6 = (TH1D*)f.Get("6");
  if (hist6) {
    double max6 = hist6->GetMaximum();
    if (max6 > 0) hist6->Scale(1.0 / max6);
    c1->cd(1);
    hist6->Draw("HIST");
  } else {
    std::cout << "Histogram '6' not found!" << std::endl;
  }
  // Load and normalize histogram 14
  TH1D* hist14 = (TH1D*)f.Get("14");
  if (hist14) {
    double max14 = hist14->GetMaximum();
    if (max14 > 0) hist14->Scale(1.0 / max14);
    c1->cd(2);
    hist14->Draw("HIST");
  } else {
    std::cout << "Histogram '14' not found!" << std::endl;
  }
}

