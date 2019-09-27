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
bool AllEqual(vector<int> vals);
void GetLimit(vector<double> mass, vector<double> width, vector<double> xsec, TString channel, TString type, TString file, TString path);

int main( int argc, char* argv[] )
{

    TString file    = "output/LimitInterpolator.root";
    TString path    = "output/result_DRP.root";
    TString channel = "ll";
    TString type    = "obs";
    vector<double> mass;
    vector<double> width;
    vector<double> xsec;

    for(int i=0; i<argc; i++)
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file   = string(argv[i+1]);
        else if(string(argv[i])=="-path"    && i+1<argc)  path   = string(argv[i+1]);
        else if(string(argv[i])=="-channel" && i+1<argc)  channel= string(argv[i+1]);
        else if(string(argv[i])=="-type"    && i+1<argc)  type   = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass   .push_back( atof(string(argv[i+1]).c_str()));
        else if(string(argv[i])=="-width"   && i+1<argc)  width  .push_back( atof(string(argv[i+1]).c_str()));
        else if(string(argv[i])=="-xsec"    && i+1<argc)  xsec   .push_back( atof(string(argv[i+1]).c_str()));
    }

    //Default values:
    if(mass.size()==0)    mass    = {4000.};
    if(width.size()==0)   width   = {3.0};
    if(xsec.size()==0)    xsec    = {-1.};

    if(channel=="lnu" && file=="output/LimitInterpolator.root") file = "output/LimitInterpolator_Wp.root";

    Initialize(file);

    vector<int> sizes = {(int)mass.size(),(int)width.size(),(int)xsec.size()};

    if(!AllEqual(sizes)) cout << "ERROR: Currently only supports equal number of (-mass, -width, -xsec) input vectors!" << endl;
    else GetLimit(mass, width, xsec, channel, type, file, path);

    return 0;
}

void Initialize(TString file)
{
    TFile* outFile = new TFile(file,"update");

    bool isWp   = file.Contains("Wp")   || file.Contains("lnu"); //decide whether these are W' or Z' inputs
    bool isCL90 = file.Contains("CL90");                         //decide whether these are 90% CL limits (currently only Z')

    if(isWp && isCL90)
    {
        cout << "ERROR: Can't do 90\% CL limits for W' yet!";
        exit(0);
    }

    vector<TString> paths;
    vector<TString> types;
    vector<double> widths; //In percent of the pole mass!

    if(isWp)
    {
        paths  = {"data/limitCurves_lnu_inclSyst.root"};
        types  = {"observed","expected"};
        widths = {1,2,5,10,15};
    }
    else if(isCL90)
    {
        paths  = {"data/limitCurves_ll_CL90_inclSyst.root"};
        types  = {"obs","exp"};
        widths = {0.0001,0.5,1.2,3.0,6.0,10.0};
    }
    else
    {
        paths  = {"data/limitCurves_ee_inclSyst.root","data/limitCurves_mm_inclSyst.root","data/limitCurves_ll_inclSyst.root"};
        types  = {"obs","exp"};
        widths = {0.0001,0.5,1.2,3.0,6.0,10.0};
    }

    TNtupleD* limitTuple = new TNtupleD("limitTuple","limitTuple","mass:width:limit:channel:type");

    TObjArray* limitMaps = new TObjArray();
    limitMaps->SetName("limitMaps");

    for(int pathIndex=0; pathIndex<paths.size(); pathIndex++)
    {
        int channelIndex = !isWp ? pathIndex : 3;

        for(int typeIndex=0; typeIndex<types.size(); typeIndex++)
        {
            TString pathShort = paths[pathIndex];
            pathShort.ReplaceAll("data/","").ReplaceAll(".root","").ReplaceAll("limitCurves_","limitMap_");
            TString mpName = (!isWp && !isCL90) ? pathShort+"_"+types[typeIndex] : isCL90 ? (pathShort+"_"+types[typeIndex]).ReplaceAll("_CL90","") : types[typeIndex]=="observed" ? "limitMap_lnu_inclSyst_obs" : "limitMap_lnu_inclSyst_exp";

            if(outFile->Get(mpName) && outFile->Get("limitTuple")) return;

            for(int widthIndex=0; widthIndex<widths.size(); widthIndex++)
            {
                TString widthString = !isWp ? TString::Format("%.6f",widths[widthIndex]) : "width" + TString::Format("%.0f",widths[widthIndex]);

                TString actualFile = paths[pathIndex];

                if(widthString=="0.000100" || widthString=="3.000000" || widthString=="10.000000") actualFile.ReplaceAll("inclSyst.root","inclSyst_1.root");
                else if(widthString=="0.500000" || widthString=="1.200000" || widthString=="6.000000" ) actualFile.ReplaceAll("inclSyst.root","inclSyst_2.root");

                TFile* file = new TFile(actualFile,"read");

                TGraphAsymmErrors* gr = (TGraphAsymmErrors*)file->Get(types[typeIndex]+"Limit_"+widthString)->Clone();

                for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++)
                {
                    double poleMass = !isWp ? gr->GetX()[xIndex] : gr->GetX()[xIndex]*1000.; //In GeV!
                    double limit    = !isWp ? gr->GetY()[xIndex] : gr->GetY()[xIndex]*1000.; //In fb!
                    limitTuple->Fill(poleMass, widths[widthIndex], limit, 1.*channelIndex, 1.*typeIndex);
                }
            }

            int n = limitTuple->Draw("mass:width:limit","channel=="+TString::Itoa(channelIndex,10)+" && type=="+TString::Itoa(typeIndex,10),"goff");
            if(n==0) cout << "empty!" << endl;

            cout << "limitTuple->Draw(\"mass:width:limit\",\"channel=="+TString::Itoa(channelIndex,10)+" && type=="+TString::Itoa(typeIndex,10)+"\",\"goff\") = " << n << endl;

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

bool AllEqual(vector<int> vals)
{
    return adjacent_find( vals.begin(), vals.end(), not_equal_to<int>() ) == vals.end();
}

void GetLimit(vector<double> mass, vector<double> width, vector<double> xsec, TString channel, TString type, TString file, TString path)
{
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile(file,"read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName);//->Clone();

    TNtupleD* result = new TNtupleD("reinterpretation","reinterpretation","mass:width:xsec:limit:excluded:channel:type");
    result->SetDirectory(0);

    //All you want to know about the interpolated limit stored as doubles in the outFile/reinterpretation ntuple, with the following scheme for non-numeric branches:
    //type:    {exp=0, obs=1}
    //channel: {ee=0, mm=1, ll=2, lnu=3}

    if(!map)
    {
        cout << "ERROR: Could not find the map " << mapName << " in " << file << " !" << endl;
        return;
    }

    for(int i=0; i<(int)mass.size(); i++)
    {
        double limit = map->Interpolate(mass[i],width[i]);
        cout << "The " << type << " limit in the " << channel << " channel at " << mass[i] << "GeV and " << width[i] << "\% width is " << limit << "fb" << endl;
        result->Fill(mass[i],width[i],xsec[i],limit, xsec[i] > limit ? 1. : 0., channel == "ee" ? 0. : channel == "mm" ? 1. : channel == "ll" ? 2. : channel == "lnu" ? 3. : -1., type == "exp" ? 0. : type == "obs" ? 1. : -1.);
    }
        
    mapFile->Close();

    cout << "\nWriting results to " << path << endl;

    TFile* outFile = new TFile(path,"recreate");
    if(result) result->Write();
    outFile->Close();
}
