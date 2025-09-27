#include "TMath.h"
//#include "<iostream>"
using namespace std;
#include "TGraph.h"

void graph_all_angle() {
Int_t nmax=25;

TCanvas *c1 = new TCanvas("c1","",200,10,700,500);
c1->SetGrid();
c1->SetLogy();

double *Energy = new double[nmax];
double *sigma_0_deg = new double[nmax];
double *sigma_13_5_deg = new double[nmax];
double *sigma_22_5_deg = new double[nmax];
double *sigma_31_5_deg = new double[nmax];
double *sigma_40_5_deg = new double[nmax];
double *sigma_49_5_deg = new double[nmax];
double *sigma_58_5_deg = new double[nmax];
double *sigma_67_5_deg = new double[nmax];
double *sigma_76_5_deg = new double[nmax];
double *sigma_85_5_deg = new double[nmax];

ifstream in;
in.open("Energy_spectra_all_angles_25MeV.txt",ios::in);
int ntimes = 0;


while(1){
in>>Energy[ntimes]>>sigma_0_deg[ntimes]>>sigma_13_5_deg[ntimes]>>sigma_22_5_deg[ntimes]>>sigma_31_5_deg[ntimes]>>sigma_40_5_deg[ntimes]>>sigma_49_5_deg[ntimes]>>sigma_58_5_deg[ntimes]>>sigma_67_5_deg[ntimes]>>sigma_76_5_deg[ntimes]>>sigma_85_5_deg[ntimes];
//cout<<Energy[ntimes]<<"\t"<<sigma[ntimes]<<endl;
if(!in.good())break;
ntimes++;

}
in.close();

TGraph *gr_0_deg = new TGraph(ntimes,Energy,sigma_0_deg);
TGraph *gr_13_5_deg = new TGraph(ntimes,Energy,sigma_13_5_deg);
TGraph *gr_22_5_deg = new TGraph(ntimes,Energy,sigma_22_5_deg);
TGraph *gr_31_5_deg = new TGraph(ntimes,Energy,sigma_31_5_deg);
TGraph *gr_40_5_deg = new TGraph(ntimes,Energy,sigma_40_5_deg);
TGraph *gr_49_5_deg = new TGraph(ntimes,Energy,sigma_49_5_deg);
TGraph *gr_58_5_deg = new TGraph(ntimes,Energy,sigma_58_5_deg);
TGraph *gr_67_5_deg = new TGraph(ntimes,Energy,sigma_67_5_deg);
TGraph *gr_76_5_deg = new TGraph(ntimes,Energy,sigma_76_5_deg);
TGraph *gr_85_5_deg = new TGraph(ntimes,Energy,sigma_85_5_deg);


gr_0_deg->GetXaxis()->SetRangeUser(0.,25.0);
gr_0_deg->SetTitle();
gr_0_deg->GetXaxis()->CenterTitle();
gr_0_deg->GetYaxis()->CenterTitle();
gr_0_deg->GetXaxis()->SetTitleSize(.05);
gr_0_deg->GetYaxis()->SetTitleSize(.05);
//gr->GetYaxis()->SetRangeUser(0.0,2.0);
//gr->SetLineColor(2);
//gr->SetLineWidth(0);
gr_0_deg->SetMarkerColor(kRed);
gr_13_5_deg->SetMarkerColor(kBlue);
gr_22_5_deg->SetMarkerColor(kViolet);

gr_0_deg->SetLineColor(kRed);
gr_13_5_deg->SetLineColor(kBlue);
gr_22_5_deg->SetLineColor(kViolet);

gr_0_deg->SetLineWidth(2);
gr_13_5_deg->SetLineWidth(2);
gr_22_5_deg->SetLineWidth(2);


gr_0_deg->SetMarkerStyle(kFullCircle);
gr_13_5_deg->SetMarkerStyle(kFullCircle);
gr_22_5_deg->SetMarkerStyle(kFullCircle);





gr_0_deg->SetMarkerSize(1.3);
gr_13_5_deg->SetMarkerSize(1.3);
gr_22_5_deg->SetMarkerSize(1.3);



gr_0_deg->GetXaxis()->SetLabelSize(0.035);
gr_0_deg->GetYaxis()->SetLabelSize(0.035);
gr_0_deg->GetYaxis()->CenterTitle(true);
gr_0_deg->GetYaxis()->CenterTitle(true);
gr_0_deg->GetYaxis()->SetNdivisions(504);
gr_0_deg->GetYaxis()->SetTitleOffset(0.85);
//gr->SetTitleOffset(1);

//gr->SetTitle("");
//gr->SetTitle("Time Resolution of different coincidence level selection vs Frequency");
gr_0_deg->GetXaxis()->SetTitle("Energy (MeV)");
gr_0_deg->GetYaxis()->SetTitle("counts");
gr_0_deg->Draw("AP");
gr_13_5_deg->Draw("same, p");
gr_22_5_deg->Draw("same, p");

TLegend *legend = new TLegend(0.78,0.7,0.88,0.85);
legend->AddEntry(gr_0_deg,"0 deg", "p");
legend->AddEntry(gr_13_5_deg,"13.5 deg", "p");
legend->AddEntry(gr_22_5_deg,"22.5 deg ", "p");
legend->SetBorderSize(0);
legend->SetTextSize(0.04);
legend->Draw("same");

delete[] Energy;
delete[] sigma_0_deg;
delete[] sigma_13_5_deg;
delete[] sigma_22_5_deg;
delete[] sigma_31_5_deg;
delete[] sigma_40_5_deg;
delete[] sigma_49_5_deg;
delete[] sigma_58_5_deg;
delete[] sigma_67_5_deg;
delete[] sigma_76_5_deg;
delete[] sigma_85_5_deg;

}
