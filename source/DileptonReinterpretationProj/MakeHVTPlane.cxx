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

TH2D* DrawTuple(TNtupleD* tuple, TString xVar, TString yVar, TString zVar, double mass, TString cond="", bool isWp=false);
void AddColorPalette(TCanvas* can, TString title, double min, double max);
void PatchUp(TH2D* hist);
TGraph* InvertMe(TGraph* graph, bool invertx, bool inverty);
TH2D* GetLimitsPlane(TH2D* widthPlane, double mass, TString channel, TString type, double overrideLimit=-1.);

int main( int argc, char* argv[] )
{
    TString file      = "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root";
    TString name      = "resultsTuple";
    TString path      = "output/HVTPlane.root";
    TString xVar      = "gTq";
    TString yVar      = "gTl";
    TString zVar      = "n_acc*1000*1000";
    TString cond      = "";
    TString channel   = "ll";
    TString type      = "obs";
    double mass       = 4000.;
    double width      = -1.;
    double limit      = -1.;
    double zMin       = -1.;
    double zMax       = -1.;

    TString options   = "";

    for(int i=0; i<argc; i++) 
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file    = string(argv[i+1]);
        else if(string(argv[i])=="-name"    && i+1<argc)  name    = string(argv[i+1]);
        else if(string(argv[i])=="-path"    && i+1<argc)  path    = string(argv[i+1]);
        else if(string(argv[i])=="-xVar"    && i+1<argc)  xVar    = string(argv[i+1]);
        else if(string(argv[i])=="-yVar"    && i+1<argc)  yVar    = string(argv[i+1]);
        else if(string(argv[i])=="-zVar"    && i+1<argc)  zVar    = string(argv[i+1]);
        else if(string(argv[i])=="-cond"    && i+1<argc)  cond    = string(argv[i+1]);
        else if(string(argv[i])=="-channel" && i+1<argc)  channel = string(argv[i+1]);
        else if(string(argv[i])=="-type"    && i+1<argc)  type    = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass    = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-width"   && i+1<argc)  width   = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-limit"   && i+1<argc)  limit   = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-zMin"    && i+1<argc)  zMin    = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-zMax"    && i+1<argc)  zMax    = atof(string(argv[i+1]).c_str());
        else                                             options += string(argv[i]) + " ";
    }

    //Three ways to run in doContour mode: (1) specify limit xsec value explicitly via -limit , (2) specify the width at which to interpolate and find the limit xsec value via -width , or (3) specify -doWidthMatching option which will interpolate to find limit xsec value corresponding to the signal width at each point in the coupling plane
    if(options.Contains("doWidthMatching") || width > 0.) limit = 1.;
    bool doContour = limit > 0. || width > 0.;

    bool isWp = (channel == "lnu"); //decide whether these are W' or Z' inputs

    gStyle->SetPalette(kRainBow);
    gStyle->SetOptStat(kFALSE);

    TFile* tFile = new TFile(file,"read");
    if(!tFile) return 0;
    if(!tFile->Get(name)) return 0;
    TNtupleD* tuple = (TNtupleD*)tFile->Get(name)->Clone();
    TH2D* hist2 = DrawTuple(tuple, xVar, yVar, zVar, mass, cond, isWp);

    TH2D* xsecLimitsPlane = 0;
    if(doContour && zVar.Contains("n_"))
    {
        if(options.Contains("doWidthMatching"))
        {
            TString widthVar = file=="data/merged_HVT_el_result.root" ? "100*((poleMass - massMin)/2.)/poleMass" : "100*width/poleMass";
            xsecLimitsPlane = GetLimitsPlane(DrawTuple(tuple, xVar, yVar, widthVar, mass, cond, isWp), mass, channel, type);
        }
        else if(width > 0)
        {
            xsecLimitsPlane = GetLimitsPlane(DrawTuple(tuple, xVar, yVar, TString::Format("%.2f",width)+"*poleMass/poleMass", mass, cond, isWp), mass, channel, type);
        }
        else if(limit > 0)
        {
            xsecLimitsPlane = GetLimitsPlane(DrawTuple(tuple, xVar, yVar, TString::Format("%.2f",width)+"*poleMass/poleMass", mass, cond, isWp), mass, channel, type, limit);
        }
        hist2->Divide(xsecLimitsPlane);
    }

    zMin = zMin > 0 ? zMin : limit<0 ? 1e-4 : 0.001;//limit*(1. - TMath::Exp(-0.001*(mass/1000.)));
    zMax = zMax > 0 ? zMax : limit<0 ? 1e6  : 2.7;//limit*(1. + TMath::Exp(-0.001*(mass/1000.)));

    hist2->SetMinimum(zMin);
    hist2->SetMaximum(zMax);

    int contN = 100;

    TCanvas* canvas_temp = new TCanvas("can_temp","can_temp",800,600);
    canvas_temp->SetRightMargin(0.2);

    hist2->SetContour(contN);
    hist2->Draw("CONT Z LIST");
    canvas_temp->Update();

    TObjArray *conts = (TObjArray*)gROOT->GetListOfSpecials()->FindObject("contours");
    TList* contLevel = NULL;
    TGraph* gc = NULL;
    TGraph* curv = NULL;

    if(!conts)
    {
        cout << "couldn't find any conts!" << endl;
        return 0;
    }

    for(int i=0; i<conts->GetSize(); i++) contLevel = (TList*)conts->At(i);

    TCanvas* canvas = new TCanvas("can","can",800,600);
    canvas->cd();
    canvas->SetRightMargin(0.2);
    TMultiGraph* mg = new TMultiGraph("mg","mg");

    if(!doContour)
    {
        canvas->SetRightMargin(0.2);
        hist2->SetContour(20);
        hist2->GetZaxis()->SetTitleOffset(1.2);
        hist2->Draw("COLZ");
        gPad->SetLogz(zVar.Contains("n_") && !options.Contains("doWidthMatching"));
    }
    else if(doContour)
    {

        TH2D* emptyHist = (TH2D*)hist2->Clone("emptyHist");
        emptyHist->Reset();
        emptyHist->Draw();

        double delta = 1; //starting value
        int winner = 0;
        vector<TGraph*> closest;

        for(int i=0; i<conts->GetSize(); i++)
        {
            contLevel = (TList*)conts->At(i);
            //cout << "contour " << i << " has " << contLevel->GetSize() << " graphs" << endl;

            curv = (TGraph*)contLevel->First();

            if(zVar.Contains("n_") && TMath::Abs(hist2->GetContourLevel(i) - limit) < delta)
            {
                delta = TMath::Abs(hist2->GetContourLevel(i) - limit);
                winner=i;
                closest.clear();
            }
            else if(zVar.Contains("poleMass") && TMath::Abs(hist2->GetContourLevel(i) - width) < delta)
            {
                delta = TMath::Abs(hist2->GetContourLevel(i) - width);
                winner=i;
                closest.clear();
            }

            for(int j = 0; j < contLevel->GetSize(); j++)
            {
                gc = (TGraph*)curv->Clone();
                gc->SetLineColor(kGray);
                gc->SetLineWidth(1);
                //gc->SetFillStyle(0);
                gc->SetName("cont_"+TString::Itoa(i,10)+"_"+TString::Itoa(j,10));
                gc->SetTitle("cont_"+TString::Itoa(i,10)+"_"+TString::Itoa(j,10));
                gc->GetXaxis()->SetLimits(-1.*hist2->GetXaxis()->GetXmin(),hist2->GetXaxis()->GetXmax());
                gc->GetYaxis()->SetRangeUser(-1*hist2->GetYaxis()->GetXmin(),hist2->GetYaxis()->GetXmax());
                if(i==winner) closest.push_back(gc);
                if(i==0 && j==0) gc->Draw("AL");
                else gc->Draw("same");
                curv = (TGraph*)contLevel->After(curv); // Get Next graph
            }
        }

        for(int k=0; k<closest.size(); k++)
        {
            closest[k]->SetLineColor(kRed);
            if(k==0)
            {
                if((!options.Contains("doWidthMatching")) && width > 0) closest[k]->SetTitle(TString::Itoa(mass/1000,10) + " TeV, "+TString::Format("%.0f",width) + "%");
                else closest[k]->SetTitle(TString::Itoa(mass/1000,10) + " TeV");
            }
            else     closest[k]->SetTitle("");
            mg->Add(closest[k],"L");
            mg->Add(InvertMe(closest[k],true,false),"L");
            mg->Add(InvertMe(closest[k],true,true),"L");
            mg->Add(InvertMe(closest[k],false,true),"L");
            //if(k==0) closest[k]->Draw("AL");
            if(k!=0) closest[k]->Draw("same");
        }

    }

    canvas->Update();

    TFile outFile(path,"recreate");
    mg->Write();
    hist2->Write();
    canvas->Write();
    if(xsecLimitsPlane) xsecLimitsPlane->Write();
    outFile.Close();

    canvas->Print(path.ReplaceAll(".root",".pdf"),"pdf");

    return 0;
}

TH2D* DrawTuple(TNtupleD* tuple, TString xVar, TString yVar, TString zVar, double mass, TString cond, bool isWp)
{
    bool is_gTl_gTq_plane = (xVar=="gTq" && yVar=="gTl") || (xVar=="gTl" && yVar=="gTq");
    bool is_gf_gPhi_plane = xVar=="gPhi";

    TString massCond  = "(poleMass==" + TString::Format("%0.2f",mass) + ")";
    TString  planeCond = is_gTl_gTq_plane ? "(gPhi<0.0001 && gPhi>-0.0001)" : is_gf_gPhi_plane ? "(TMath::Abs(gTq-gTl)<0.000001)" : "";
    if(isWp) planeCond = is_gTl_gTq_plane ? "(plane==0)"                    : is_gf_gPhi_plane ? "(plane==1)"                     : "";
    if(cond=="") cond = massCond + " && " + planeCond;

    double xMin = isWp && is_gf_gPhi_plane ? -0.005 : is_gTl_gTq_plane ? -0.005 : is_gf_gPhi_plane ? -0.015 : 0.;
    double xMax = isWp && is_gf_gPhi_plane ? 3.005 : is_gTl_gTq_plane ?  1.005 : is_gf_gPhi_plane ?  3.015 : 10.;
    double yMin = -0.005;
    double yMax =  1.005;

    int xBins = isWp && is_gf_gPhi_plane ? 301 : 101;
    int yBins = 101;

    //Draw ntuple
    int n = tuple->Draw(xVar+":"+yVar+":"+zVar, cond, "goff");
    if(n==0) cout << "empty!" << endl;

    TH2D* hist2 = new TH2D("hist2","hist2",xBins,xMin,xMax,yBins,yMin,yMax);

    TString mediatorLabel = isWp ? "W'" : "Z'";

    hist2->GetXaxis()->SetTitle(xVar == "gTl" ? "lepton coupling g_{l}" : xVar == "gTq" ? "quark coupling g_{q}" : xVar == "gPhi" ? "Higgs and vector boson coupling g_{H}" : xVar);
    hist2->GetYaxis()->SetTitle(yVar == "gTq" ? "quark coupling g_{q}"  : is_gf_gPhi_plane ? "Fermion coupling g_{f}" : yVar == "gTl" ? "lepton coupling g_{l}" : yVar);
    hist2->GetZaxis()->SetTitle(zVar.Contains("n_") ? "#sigma BR [fb]" : zVar.Contains("width") || (zVar.Contains("100")&&zVar.Contains("massMin")&&zVar.Contains("poleMass")) ? "#Gamma/M_{"+mediatorLabel+"} [%]" : zVar);

    hist2->FillN(n,tuple->GetV1(),tuple->GetV2(),tuple->GetV3());

    //PatchUp(hist2);

    return hist2;
}

void AddColorPalette(TCanvas* can, TString title, double min, double max)
{
  //TCanvas* auxc = new TCanvas("auxc", "", 800,600);
  TH2F* auxh = new TH2F("auxh", "", 10, 0., 1., 10, 0., 1.);
  auxh->SetMinimum(min);
  auxh->SetMaximum(max);
  auxh->SetEntries(1);
  auxh->GetZaxis()->SetTitle(title);
  auxh->GetZaxis()->SetNdivisions(20/*gStyle->GetNumberContours()*/);
  auxh->Draw("zcol same");
  can->Update();
  //return (TPaletteAxis*)auxh->GetListOfFunctions()->FindObject("palette");
}

void PatchUp(TH2D* hist)
{
    double thresh = 1e-12;

    for(int yIndex=1; yIndex<=hist->GetNbinsY(); yIndex++)
    {
        for(int xIndex=1; xIndex<=hist->GetNbinsX(); xIndex++)
        {
            int thisBin = hist->GetBin(xIndex,yIndex);
            if(hist->GetBinContent(thisBin) < thresh)
            {
                cout << "Offender at row " << xIndex << " and column " << yIndex << endl;
                //hist->SetBinContent(thisBin,hist->Interpolate(hist->GetXaxis()->GetBinCenter(xIndex),hist->GetYaxis()->GetBinCenter(yIndex)));

                double mean = 0;
                int width = 1;
                int nAvg = 0;

                vector<int> bins;
                for(int m=-1*width; m<=width; m++)
                {
                    for(int n=-1*width; n<=width; n++)
                    {
                        if(xIndex+m <= hist->GetNbinsX() && xIndex+m >= 1 && yIndex+n <= hist->GetNbinsY() && yIndex+n >= 1)
                        {
                            bins.push_back(hist->GetBin(xIndex+m,yIndex+n));
                        }
                    }
                }

                for(int i=0; i<bins.size(); i++)
                {
                    if(bins[i] > 0.1 &&  hist->GetBinContent(bins[i]) > thresh)
                    {
                        mean += hist->GetBinContent(bins[i]);
                        nAvg++;
                    }
                }

                mean /= nAvg;

                hist->SetBinContent(thisBin,mean);
            }
        }
    }
}

TGraph* InvertMe(TGraph* graph, bool invertx, bool inverty)
{
    TGraph* inverted = (TGraph*)graph->Clone();
    TString oldName = graph->GetName();
    TString tag = invertx && inverty ? "_invertxy" : invertx ? "_invertx" : inverty ? "_inverty" : "";
    inverted->SetName(oldName + tag);
    inverted->SetTitle("");

    for(int i=0; i<inverted->GetN(); i++)
    {
        if(invertx && inverty) inverted->SetPoint(i,-1.*inverted->GetX()[i],-1.*inverted->GetY()[i]);
        else if(invertx)       inverted->SetPoint(i,-1.*inverted->GetX()[i],inverted->GetY()[i]);
        else if(inverty)       inverted->SetPoint(i,inverted->GetX()[i],-1.*inverted->GetY()[i]);
    }
    return inverted;
}

TH2D* GetLimitsPlane(TH2D* widthPlane, double mass, TString channel, TString type, double overrideLimit)
{
    TH2D* hist = (TH2D*)widthPlane->Clone("limitsPlane");
    hist->SetName("limitsPlane");
    hist->SetTitle("limitsPlane");
    hist->GetZaxis()->SetTitle("#sigma BR [fb] ("+type+")");

    double min = 999.;
    double max = -1.;

    //Fetch the TGraph2D storing limit information
    TString interpName = channel == "lnu" ? "output/LimitInterpolator_Wp.root" : "output/LimitInterpolator.root";
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile(interpName,"read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName);//->Clone();
    if(!map) cout << "ERROR! the map " << mapName << " doesn't exist!" << endl;

    for(int yIndex=1; yIndex<=hist->GetNbinsY(); yIndex++)
    {
        for(int xIndex=1; xIndex<=hist->GetNbinsX(); xIndex++)
        {
            int thisBin = hist->GetBin(xIndex,yIndex);

            double width = widthPlane->GetBinContent(thisBin);
            double limit = overrideLimit > 0 ? overrideLimit : map->Interpolate(mass,width);

            if((limit-0.)<0.00000001)
            {
                cout << "ERROR: width " << width << " outside interpolation range! Possible for Wp (channel==lnu)" << endl;
                if(channel == "lnu" && width < 1.)
                {
                    cout << "Using smallest width (1%) available for limits in lnu channel..." << endl;
                    limit = map->Interpolate(mass,1.);
                }
            }

            cout << "The " << type << " limit in the " << channel << " channel " << mass << "GeV and " << width << "\% width is " << limit << "fb" << endl;

            if(limit<min) min = limit/2.;
            if(limit>max) max = limit;

            hist->SetBinContent(thisBin,limit);
        }
    }

    mapFile->Close();

    hist->SetMinimum(min);
    hist->SetMaximum(max);

    return hist;
}
