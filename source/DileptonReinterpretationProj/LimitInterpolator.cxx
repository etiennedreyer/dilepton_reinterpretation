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
vector<double> GetBoundaries(TGraph* gr);
vector<double> GetBoundaries(vector<double> centers);
void AddGraphToTuple(TGraph* gr, TNtupleD* tuple, double width, int channel, int type);
void AddGraphToMap(TGraph* gr, TGraph2D* mp, double yVal);
void AddGraphToMap(TGraph* gr, TH2D* mp, double yVal);
void GetLimit(double mass, double width, TString channel="ll", TString type="obs");

int main( int argc, char* argv[] )
{

    TString file      = "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root";
    TString name      = "resultsTuple";
    TString path      = "output/HVTPlane.root";
    double mass       = 4000.;
    double width      = 3.0;
    TString channel   = "ll";
    TString type      = "obs";

    for(int i=0; i<argc; i++)
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file    = string(argv[i+1]);
        else if(string(argv[i])=="-name"    && i+1<argc)  name    = string(argv[i+1]);
        else if(string(argv[i])=="-path"    && i+1<argc)  path    = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass    = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-width"   && i+1<argc)  width   = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-channel" && i+1<argc)  channel = string(argv[i+1]);
        else if(string(argv[i])=="-type"    && i+1<argc)  type    = string(argv[i+1]);
    }

    Initialize();

    GetLimit(mass, width, channel, type);

    return 0;
}

void Initialize()
{
    TFile* outFile = new TFile("data/LimitInterpolator.root","update");

    vector<TString> paths = {"data/limitCurves_ee_inclSyst.root","data/limitCurves_mm_inclSyst.root","data/limitCurves_ll_inclSyst.root"};
    vector<TString> types = {"obs","exp"};
    vector<double> widths = {0.0001,0.5,1.2,3.0,6.0,10.0};

    TNtupleD* limitTuple = new TNtupleD("limitTuple","limitTuple","mass:width:limit:channel:type");
    //exp=0, obs=1, ee=0, mm=1, ll=2

    TObjArray* limitMaps = new TObjArray();
    limitMaps->SetName("limitMaps");

    for(int pathIndex=0; pathIndex<paths.size(); pathIndex++)
    {
        TString channel = paths[pathIndex].Contains("ee") ? "ee" : paths[pathIndex].Contains("mm") ? "mm" : paths[pathIndex].Contains("ll") ? "ll" : "";

        for(int typeIndex=0; typeIndex<types.size(); typeIndex++)
        {
            TString pathShort = paths[pathIndex];
            pathShort.ReplaceAll("data/","").ReplaceAll(".root","").ReplaceAll("limitCurves_","limitMap_");

            //TGraph2D* mp = new TGraph2D();
            //TH2D* mp = 0;//new TGraph2D();
            TString mpName = pathShort+"_"+types[typeIndex];

            if(outFile->Get(mpName)) continue;

            for(int widthIndex=0; widthIndex<widths.size(); widthIndex++)
            {
                TFile* file = new TFile(paths[pathIndex],"read");
                TGraphAsymmErrors* gr = (TGraphAsymmErrors*)file->Get(types[typeIndex]+"Limit_"+TString::Format("%.6f",widths[widthIndex]))->Clone();

                //if(!mp)
                //{
                //    mp = new TH2D(mpName,mpName,gr->GetN(),&GetBoundaries(gr)[0],widths.size(),&GetBoundaries(widths)[0]);
                //}
                //mp->SetNpx(gr->GetN());
                //mp->SetNpy(widths.size());
                AddGraphToTuple (gr, limitTuple, widths[widthIndex], pathIndex, typeIndex);
                //AddGraphToMap   (gr,mp,widths[widthIndex]);
            }

            int n = limitTuple->Draw("mass:width:limit","channel=="+TString::Itoa(pathIndex,10)+" && type=="+TString::Itoa(typeIndex,10),"goff");
            if(n==0) cout << "empty!" << endl;

            cout << "limitTuple->Draw(\"mass:width:limit\",\"channel==\""+TString::Itoa(pathIndex,10)+"\" && type==\""+TString::Itoa(typeIndex,10)+"\",\"goff\") = " << n << endl;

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

vector<double> GetBoundaries(TGraph* gr)
{
    vector<double> centers;

    for (int xIndex=0; xIndex<(int)gr->GetXaxis()->GetNbins(); xIndex++) centers.push_back(gr->GetXaxis()->GetBinCenter(xIndex));

    //cout << "graph has " << (int)gr->GetXaxis()->GetNbins() << " entries" << endl;
    return GetBoundaries(centers);
}

vector<double> GetBoundaries(vector<double> centers)
{
    vector<double> edges = {centers[0] - (centers[1] - centers[0])/2.};
    for (int i=0; i<(int)centers.size()-1; i++) edges.push_back(edges[i] + 2*(centers[i] - edges[i]));
    edges.push_back(centers[centers.size()-1] + 2*(centers[centers.size()-1] - edges[edges.size()-1]));

    /*
    cout << "First center = " << centers[0] << endl;
    cout << "Printing " << edges.size() << " edges..." << endl;
    for (int i=0; i<(int)edges.size(); i++) cout << edges[i] << endl;
    cout << "Last center = " << centers[centers.size()-1] << endl;
    */

    return edges;
}

void AddGraphToTuple(TGraph* gr, TNtupleD* limitTuple, double width, int channel, int type)
{
    for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++)
    {
        limitTuple->Fill(gr->GetX()[xIndex], width, gr->GetY()[xIndex], 1.*channel, 1.*type);
    }
}

void AddGraphToMap(TGraph* gr, TGraph2D* mp, double yVal)
{
    for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++) mp->SetPoint(mp->GetN()+xIndex , gr->GetX()[xIndex], yVal, gr->Eval(xIndex));
}

void AddGraphToMap(TGraph* gr, TH2D* mp, double yVal)
{
    for (int xIndex=0; xIndex<(int)gr->GetN(); xIndex++) mp->Fill(gr->GetX()[xIndex], yVal, gr->Eval(xIndex));
}

void GetLimit(double mass, double width, TString channel, TString type)
{
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile("data/LimitInterpolator.root","read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName)->Clone();
    //TH2D* map = (TH2D*)mapFile->Get(mapName)->Clone();
    //TNtupleD* limitTuple = (TNtupleD*)mapFile->Get("limitTuple");

    if(!map)
    {
        cout << "ERROR: Could not find the map " << mapName << " in data/LimitInterpolator.root !" << endl;
        return;
    }

    //int channelIndex = channel=="ee" ? channelIndex=0 : channel=="mm" ? channelIndex=1 : channel=="ll" ? channelIndex=2 : -1;
    //int typeIndex = type=="exp" ? typeIndex=0 : type=="obs" ? typeIndex=1 : -1;
    //TString massCond = "(mass > " + TString::Format("%.2f",mass*0.8) + ") && (mass < " + TString::Format("%.2f",mass*1.2) + ")";
    //int n = limitTuple->Draw("mass:width:limit",massCond + " && channel=="+TString::Itoa(channelIndex,10)+" && type=="+TString::Itoa(typeIndex,10),"goff");
    //cout << "limitTuple->Draw(\"mass:width:limit\","+massCond+" && \"channel==\""+TString::Itoa(channelIndex,10)+"\" && type==\""+TString::Itoa(typeIndex,10)+"\",\"goff\") = " << n << endl;
    //TGraph2D* map = new TGraph2D(n,limitTuple->GetV1(),limitTuple->GetV2(),limitTuple->GetV3());
    //map->SetName("test");

    TFile* outFile = new TFile("test.root","recreate");
    map->Write();
    TCanvas* testCan = new TCanvas("test","test",800,600);
    map->Draw("COLZ");
    testCan->Write();
    outFile->Close();

    double limit = map->Interpolate(mass,width);
    cout << "The " << type << " limit in the " << channel << " channel " << mass << "GeV and " << width << "\% width is " << limit << "fb" << endl;
}
