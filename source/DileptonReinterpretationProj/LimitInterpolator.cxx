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
void GetLimit(double mass, double width, TString channel="ll", TString type="obs");

int main( int argc, char* argv[] )
{

    TString file      = "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root";
    TString name      = "resultsTuple";
    TString path      = "output/HVTPlane.root";
    double mass       = 4000.;
    double width      = 3.0;

    for(int i=0; i<argc; i++)
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file  = string(argv[i+1]);
             if(string(argv[i])=="-name"    && i+1<argc)  name  = string(argv[i+1]);
             if(string(argv[i])=="-path"    && i+1<argc)  path  = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass  = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-width"   && i+1<argc)  width = atof(string(argv[i+1]).c_str());
    }

    Initialize();

    GetLimit(mass, width);

    return 0;
}

void Initialize()
{
    TFile* outFile = new TFile("data/LimitInterpolator.root","update");

    vector<TString> paths = {"data/limitCurves_ee_inclSyst.root","data/limitCurves_mm_inclSyst.root","data/limitCurves_ll_inclSyst.root"};
    vector<TString> types = {"obs","exp"};
    vector<double> widths = {0.0001,0.5,1.2,3.0,6.0,10.0};

    TObjArray* limitMaps = new TObjArray();
    limitMaps->SetName("limitMaps");

    for(int pathIndex=0; pathIndex<paths.size(); pathIndex++)
    {
        for(int typeIndex=0; typeIndex<types.size(); typeIndex++)
        {
            TString pathShort = paths[pathIndex];
            pathShort.ReplaceAll("data/","").ReplaceAll(".root","").ReplaceAll("limitCurves_","limitMap_");

            TGraph2D* mp = new TGraph2D();
            mp->SetName(pathShort+"_"+types[typeIndex]);
            mp->SetTitle(pathShort+"_"+types[typeIndex]);

            if(outFile->Get(mp->GetName())) continue;

            for(int widthIndex=0; widthIndex<widths.size(); widthIndex++)
            {
                TFile* file = new TFile(paths[pathIndex],"read");
                TGraphAsymmErrors* gr = (TGraphAsymmErrors*)file->Get(types[typeIndex]+"Limit_"+TString::Format("%.6f",widths[widthIndex]))->Clone();

                mp->SetNpx(gr->GetN());
                mp->SetNpy(widths.size());
                AddGraphToMap(gr,mp,widths[widthIndex]);
            }

            limitMaps->Add(mp);
                
        }
    }

    outFile->cd();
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

void GetLimit(double mass, double width, TString channel, TString type)
{
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile("data/LimitInterpolator.root","read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName)->Clone();
    if(!map)
    {
        cout << "ERROR: Could not find the map " << mapName << " in data/LimitInterpolator.root !" << endl;
        return;
    }

    TFile* outFile = new TFile("test.root","recreate");
    map->Write();
    TCanvas* testCan = new TCanvas("test","test",800,600);
    map->Draw("COLZ");
    testCan->Write();
    outFile->Close();

    double limit = map->Interpolate(mass,width);
    cout << "The " << type << " limit in the " << channel << " channel at mass " << mass << " and width " << width << " is " << limit << endl;
}
