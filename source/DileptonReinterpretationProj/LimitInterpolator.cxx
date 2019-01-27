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

void Initialize(TString file);
void GetLimit(double mass, double width, double xsec, TString channel, TString type, TString file, TString path);

int main( int argc, char* argv[] )
{

    TString file      = "output/HVTPlane.root";
    TString name      = "resultsTuple";
    TString path      = "output/result_DRP.root";
    double mass       = 4000.;
    double width      = 3.0;
    double xsec       = -1.;
    TString channel   = "ll";
    TString type      = "obs";

    for(int i=0; i<argc; i++)
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file    = string(argv[i+1]);
        else if(string(argv[i])=="-name"    && i+1<argc)  name    = string(argv[i+1]);
        else if(string(argv[i])=="-path"    && i+1<argc)  path    = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass    = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-width"   && i+1<argc)  width   = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-xsec"    && i+1<argc)  xsec    = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-channel" && i+1<argc)  channel = string(argv[i+1]);
        else if(string(argv[i])=="-type"    && i+1<argc)  type    = string(argv[i+1]);
    }

    Initialize(file);

    GetLimit(mass, width, xsec, channel, type, file, path);

    return 0;
}

void Initialize(TString file)
{
    TFile* outFile = new TFile(file,"update");

    vector<TString> paths = {"data/limitCurves_ee_inclSyst.root","data/limitCurves_mm_inclSyst.root","data/limitCurves_ll_inclSyst.root"};
    vector<TString> types = {"obs","exp"};
    vector<double> widths = {0.0001,0.5,1.2,3.0,6.0,10.0};

    TNtupleD* limitTuple = new TNtupleD("limitTuple","limitTuple","mass:width:limit:channel:type");
    //exp=0, obs=1, ee=0, mm=1, ll=2

    TObjArray* limitMaps = new TObjArray();
    limitMaps->SetName("limitMaps");

    for(int pathIndex=0; pathIndex<paths.size(); pathIndex++)
    {
        for(int typeIndex=0; typeIndex<types.size(); typeIndex++)
        {
            TString pathShort = paths[pathIndex];
            pathShort.ReplaceAll("data/","").ReplaceAll(".root","").ReplaceAll("limitCurves_","limitMap_");
            TString mpName = pathShort+"_"+types[typeIndex];

            if(outFile->Get(mpName)) continue;

            for(int widthIndex=0; widthIndex<widths.size(); widthIndex++)
            {
                TFile* file = new TFile(paths[pathIndex],"read");
                TGraphAsymmErrors* gr = (TGraphAsymmErrors*)file->Get(types[typeIndex]+"Limit_"+TString::Format("%.6f",widths[widthIndex]))->Clone();

                for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++)
                {
                    limitTuple->Fill(gr->GetX()[xIndex], widths[widthIndex], gr->GetY()[xIndex], 1.*pathIndex, 1.*typeIndex);
                }
            }

            int n = limitTuple->Draw("mass:width:limit","channel=="+TString::Itoa(pathIndex,10)+" && type=="+TString::Itoa(typeIndex,10),"goff");
            if(n==0) cout << "empty!" << endl;

            cout << "limitTuple->Draw(\"mass:width:limit\",\"channel=="+TString::Itoa(pathIndex,10)+" && type=="+TString::Itoa(typeIndex,10)+"\",\"goff\") = " << n << endl;

            TGraph2D* mp = new TGraph2D(n,limitTuple->GetV1(),limitTuple->GetV2(),limitTuple->GetV3());
            mp->SetName(mpName);
            mp->SetTitle(mpName);

            limitMaps->Add(mp);

        }
    }

    outFile->cd();
    limitTuple->Write();
    limitMaps->Write();
    outFile->Close();
}

void GetLimit(double mass, double width, double xsec, TString channel, TString type, TString file, TString path)
{
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile(file,"read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName);//->Clone();

    if(!map)
    {
        cout << "ERROR: Could not find the map " << mapName << " in data/LimitInterpolator.root !" << endl;
        return;
    }

    double limit = map->Interpolate(mass,width);

    mapFile->Close();

    cout << "The " << type << " limit in the " << channel << " channel at " << mass << "GeV and " << width << "\% width is " << limit << "fb" << endl;

    cout << "Writing results to " << path << endl;

    TFile* outFile = new TFile(path,"recreate");
    TNtupleD* result = new TNtupleD("reinterpretation","reinterpretation","mass:width:xsec:limit:excluded:channel:type");
    result->Fill(mass,width,xsec,limit, xsec > limit ? 1. : 0., channel == "ee" ? 0. : channel == "mm" ? 1. : channel == "ll" ? 2. : -1., type == "exp" ? 0. : type == "obs" ? 1. : -1.);
    result->Write();
    outFile->Close();
}
