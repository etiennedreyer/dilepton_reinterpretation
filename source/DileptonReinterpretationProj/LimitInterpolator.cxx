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

void Initialize();
void AddGraphToMap(TGraph* gr, TGraph2D* mp, double yVal);

int main( int argc, char* argv[] )
{
    Initialize();
    return 0;
}

void Initialize()
{
    vector<TString> paths = {"data/limitCurves_ee_inclSyst.root","data/limitCurves_mm_inclSyst.root","data/limitCurves_ll_inclSyst.root"};
    vector<TString> limits = {"obs","exp"};
    vector<double> widths = {0.0001,0.5,1.2,3.0,6.0,10.0};

    TObjArray* limitMaps = new TObjArray();

    for(int pathIndex=0; pathIndex<paths.size(); pathIndex++)
    {
        for(int limitIndex=0; limitIndex<limits.size(); limitIndex++)
        {
            TString pathShort = paths[pathIndex];
            pathShort.ReplaceAll("data/","").ReplaceAll(".root","").ReplaceAll("limitCurves_","limitMap_");

            TGraph2D* mp = new TGraph2D();
            mp->SetName(pathShort+"_"+limits[limitIndex]);
            mp->SetTitle(pathShort+"_"+limits[limitIndex]);

            for(int widthIndex=0; widthIndex<widths.size(); widthIndex++)
            {
                TFile* file = new TFile(paths[pathIndex],"read");
                TGraphAsymmErrors* gr = (TGraphAsymmErrors*)file->Get(limits[limitIndex]+"Limit_"+TString::Format("%.6f",widths[widthIndex]))->Clone();

                mp->SetNpx(gr->GetN());
                mp->SetNpy(widths.size());
                AddGraphToMap(gr,mp,widths[widthIndex]);
            }

            limitMaps->Add(mp);
                
        }
    }

    TFile* outFile = new TFile("data/LimitInterpolator.root","recreate");
    limitMaps->Write();
    outFile->Close();
}

void AddGraphToMap(TGraph* gr, TGraph2D* mp, double yVal)
{
    for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++)
    {
        mp->SetPoint(mp->GetN()+xIndex , gr->GetX()[xIndex], yVal, gr->Eval(xIndex));
    }
}
