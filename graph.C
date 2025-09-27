#include "TMath.h"
#include "<iostream>"
using namespace std;
#include "TGraph.h"

void graph() {
Int_t nmax=20;

TCanvas *c1 = new TCanvas("c1","",200,10,700,500);
c1->SetGrid();
c1->SetLogy();

double *Energy = new double[nmax];
double *sigma = new double[nmax];

ifstream in;
in.open("Energy_spectra.txt",ios::in);
int ntimes = 0;

while(1){
in>>Energy[ntimes]>>sigma[ntimes];
cout<<Energy[ntimes]<<"\t"<<sigma[ntimes]<<endl;
if(!in.good())break;
ntimes++;

}
in.close();

TGraph *gr = new TGraph(ntimes,Energy,sigma);
gr->GetXaxis()->SetRangeUser(0.,20.0);
gr->SetTitle();
gr->GetXaxis()->CenterTitle();
gr->GetYaxis()->CenterTitle();
gr->GetXaxis()->SetTitleSize(.05);
gr->GetYaxis()->SetTitleSize(.05);
//gr->GetYaxis()->SetRangeUser(0.0,2.0);
//gr->SetLineColor(2);
//gr->SetLineWidth(0);
gr->SetMarkerColor(kRed);
gr->SetMarkerStyle(kFullCircle);
gr->SetMarkerSize(1.3);
gr->GetXaxis()->SetLabelSize(0.035);
gr->GetYaxis()->SetLabelSize(0.035);
gr->GetYaxis()->CenterTitle(true);
gr->GetYaxis()->CenterTitle(true);
gr->GetYaxis()->SetNdivisions(504);
gr->GetYaxis()->SetTitleOffset(0.85);
//gr->SetTitleOffset(1);

//gr->SetTitle("");
//gr->SetTitle("Time Resolution of different coincidence level selection vs Frequency");
gr->GetXaxis()->SetTitle("Energy (MeV)");
gr->GetYaxis()->SetTitle("counts");
gr->Draw("AP");

delete[] Energy;
delete[] sigma;

}
