#include <iostream>
#include <vector>

#include "TFile.h"
#include "TH2.h"
#include "TObjArray.h"
#include "TMath.h"
#include "TTree.h"
#include "TObject.h"
#include "TNtupleD.h"
#include "TCanvas.h"
#include "TGraph.h"
#include "TGraph2D.h"
#include "TGraphAsymmErrors.h"
#include "TMultiGraph.h"
#include <TStyle.h>
#include "TROOT.h"

using namespace std;

int main( int argc, char* argv[] )
{
    gStyle->SetPalette(kRainBow);

    TString fileNew      = "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root_plane_4000.root";
    TString nameNew      = "hist2";
    TString fileOld      = "data/combination_2DCrossSecMaps_el/2DCrossSecGqGlPlane_t05_r05_gH_p0.root";
    TString nameOld      = "accepCrossSec_4000";
    TString path         = "output/makeComparison.root";

    for(int i=0; i<argc; i++)
    {
             if(string(argv[i])=="-fileNew"    && i+1<argc)  fileNew    = string(argv[i+1]);
        else if(string(argv[i])=="-nameNew"    && i+1<argc)  nameNew    = string(argv[i+1]);
        else if(string(argv[i])=="-fileOld"    && i+1<argc)  fileOld    = string(argv[i+1]);
        else if(string(argv[i])=="-nameOld"    && i+1<argc)  nameOld    = string(argv[i+1]);
        else if(string(argv[i])=="-path"       && i+1<argc)  path       = string(argv[i+1]);
    }

    TFile* tFileNew = new TFile(fileNew,"read");
    TH2D* histNew = (TH2D*)tFileNew->Get(nameNew)->Clone();
    histNew->SetDirectory(0);
    tFileNew->Close();

    TFile* tFileOld = new TFile(fileOld,"read");

    TH2D* histOld = 0;

    if(nameOld.Contains("accepCrossSec_"))
    {
        TObjArray* arrayOld = (TObjArray*)tFileOld->Get("accepCrossSec");
        histOld = (TH2D*)arrayOld->FindObject(nameOld)->Clone();
    }
    else
    {
        histOld = (TH2D*)tFileOld->Get(nameOld)->Clone();
    }

    histOld->SetDirectory(0);
    tFileOld->Close();
    
    TH2D* histRatio = (TH2D*)histNew->Clone("histRatio");
    histRatio->Divide(histOld);

/*
    histRatio->Reset();

    for(int yIndex=1; yIndex<histRatio->GetNbinsY()+1; yIndex++)
    {
        for(int xIndex=1; xIndex<histRatio->GetNbinsX()+1; xIndex++)
        {
            int thisBin = histRatio->GetBin(xIndex,yIndex);
            histRatio->SetBinContent(thisBin,hist2->Interpolate(histRatio->GetXaxis()->GetBinCenter(xIndex),histRatio->GetYaxis()->GetBinCenter(yIndex)));
        }
    }
*/
    TString mass = fileNew.Contains("3000") ? "3000" : fileNew.Contains("4000") ? "4000" : fileNew.Contains("5000") ? "5000" : "";

    histRatio->SetTitle("ratio new/old xsec at " + mass + " GeV");
    histRatio->SetMinimum(0.5);
    histRatio->SetMaximum(1.5);
    histRatio->GetZaxis()->SetTitle("#sigma / #sigma");

    TCanvas* can = new TCanvas("can","can",800,600);
    can->SetRightMargin(0.2);
    histRatio->Draw("colz");

    cout << "Writing ratio to " << path << endl;

    TFile outFile(path,"recreate");
    histNew->Write();
    histOld->Write();
    histRatio->Write();
    can->Write();
    outFile.Close();

    can->Print(path.ReplaceAll("root","pdf"),"pdf");

    return 0;
}
