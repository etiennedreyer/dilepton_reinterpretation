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

TH2D* DrawTuple(TNtupleD* tuple, TString xVar, TString yVar, TString zVar, double mass, TString cond="");
void AddColorPalette(TCanvas* can, TString title, double min, double max);
void PatchUp(TH2D* hist);
TGraph* InvertMe(TGraph* graph, bool invertx, bool inverty);
TH2D* GetLimitsPlane(TH2D* widthPlane, double mass);

int main( int argc, char* argv[] )
{
    TString file      = "data/merged_HVT_el_result_5sqrtMass_nokFactor_noPtEtaCuts.root";
    TString name      = "resultsTuple";
    TString path      = "output/HVTPlane.root";
    TString xVar      = "gTq";
    TString yVar      = "gTl";
    TString zVar      = "n_acc*1000*1000";
    TString cond      = "";
    double mass       = 4000.;
    double width      =  3.;
    double limit      = -1.;
    double zMin       = -1.;
    double zMax       = -1.;

    TString options   = "";

    for(int i=0; i<argc; i++) 
    {
             if(string(argv[i])=="-file"    && i+1<argc)  file  = string(argv[i+1]);
        else if(string(argv[i])=="-name"    && i+1<argc)  name  = string(argv[i+1]);
        else if(string(argv[i])=="-path"    && i+1<argc)  path  = string(argv[i+1]);
        else if(string(argv[i])=="-xVar"    && i+1<argc)  xVar  = string(argv[i+1]);
        else if(string(argv[i])=="-yVar"    && i+1<argc)  yVar  = string(argv[i+1]);
        else if(string(argv[i])=="-zVar"    && i+1<argc)  zVar  = string(argv[i+1]);
        else if(string(argv[i])=="-cond"    && i+1<argc)  cond  = string(argv[i+1]);
        else if(string(argv[i])=="-mass"    && i+1<argc)  mass  = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-width"   && i+1<argc)  width = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-limit"   && i+1<argc)  limit = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-zMin"    && i+1<argc)  zMin  = atof(string(argv[i+1]).c_str());
        else if(string(argv[i])=="-zMax"    && i+1<argc)  zMax  = atof(string(argv[i+1]).c_str());
        else                                           options += string(argv[i]) + " ";
    }

/*
    bool is_gTl_gTq_plane = xVar=="gTq" && yVar=="gTl" || xVar=="gTl" && yVar=="gTq";
    bool is_gf_gPhi_plane = xVar=="gPhi";
*/
    bool doContour = limit > 0.;

    gStyle->SetPalette(kRainBow);
    gStyle->SetOptStat(kFALSE);

    TFile* tFile = new TFile(file,"read");
    if(!tFile) return 0;
    if(!tFile->Get(name)) return 0;
    TNtupleD* tuple = (TNtupleD*)tFile->Get(name)->Clone();
/*
    TString massCond  = "(poleMass==" + TString::Format("%0.2f",mass) + ")";
    //TString widthCond = "(100*width/poleMass==" + TString::Format("%0.2f",width) + ")";
    if(cond=="") cond = is_gTl_gTq_plane ? massCond + " && gPhi<0.0001 && gPhi>-0.0001": is_gf_gPhi_plane ?  massCond + " && TMath::Abs(gTq-gTl)<0.000001"  : "";

    double xMin = is_gTl_gTq_plane ? -0.005 : is_gf_gPhi_plane ? -0.015 : 0.;
    double xMax = is_gTl_gTq_plane ?  1.005 : is_gf_gPhi_plane ?  3.015 : 10.;
    double yMin = -0.005;
    double yMax =  1.005;

           zMin = zMin > 0 ? zMin : limit<0 ? 1e-4 : limit*(1. - TMath::Exp(-0.1*(mass/1000.)));
           zMax = zMax > 0 ? zMax : limit<0 ? 1e6  : limit*(1. + TMath::Exp(-0.1*(mass/1000.)));

    //Draw ntuple
    int n = tuple->Draw(xVar+":"+yVar+":"+zVar, cond, "goff");

    if(n==0) cout << "empty!" << endl;

    TCanvas* canvas_temp = new TCanvas("can_temp","can_temp",800,600);
    canvas_temp->SetRightMargin(0.2);

    TH2D* hist2 = new TH2D("hist2","hist2",101,xMin,xMax,101,yMin,yMax);

    hist2->GetXaxis()->SetTitle(xVar == "gTl" ? "lepton coupling g_{l}" : xVar == "gTq" ? "quark coupling g_{q}" : xVar == "gPhi" ? "Higgs and vector boson coupling g_{H}" : xVar);
    hist2->GetYaxis()->SetTitle(yVar == "gTq" ? "quark coupling g_{q}"  : is_gf_gPhi_plane ? "Fermion coupling g_{f}" : yVar == "gTl" ? "lepton coupling g_{l}" : yVar);
    hist2->GetZaxis()->SetTitle(zVar.Contains("n_") ? "#sigma BR [fb]" : zVar.Contains("width") ? "#Gamma/M_{Z'} [%]" : zVar);

    hist2->FillN(n,tuple->GetV1(),tuple->GetV2(),tuple->GetV3());

    PatchUp(hist2);
*/
    TH2D* hist2 = DrawTuple(tuple, xVar, yVar, zVar, mass, cond);

    zMin = zMin > 0 ? zMin : limit<0 ? 1e-4 : limit*(1. - TMath::Exp(-0.1*(mass/1000.)));
    zMax = zMax > 0 ? zMax : limit<0 ? 1e6  : limit*(1. + TMath::Exp(-0.1*(mass/1000.)));

    hist2->SetMinimum(zMin);
    hist2->SetMaximum(zMax);

    int contN = 100;

    /*// doesn't work
    double* contList = new double[contN];
    //contList[0] = limit;

    for(int l=0; l<contN; l++)
    {
        contList[l] = l*1.*(zMax-zMin)/contN;
    }

    //hist2->SetContour(contN,contList);
    */

    TCanvas* canvas_temp = new TCanvas("can_temp","can_temp",800,600);
    canvas_temp->SetRightMargin(0.2);

    hist2->SetContour(contN);
    hist2->Draw("CONT Z LIST");
    canvas_temp->Update();

    //gROOT->GetListOfSpecials()->Print();

    TObjArray *conts = (TObjArray*)gROOT->GetListOfSpecials()->FindObject("contours");
    TList* contLevel = NULL;
    TGraph* gc = NULL;
    TGraph* curv = NULL;

    if(!conts)
    {
        cout << "couldn't find any conts!" << endl;
        return 0;
    }

    for(int i=0; i<conts->GetSize(); i++)
    {
        contLevel = (TList*)conts->At(i);
        //cout << "contour " << i << " has " << contLevel->GetSize() << " graphs" << endl;
    }

    TCanvas* canvas = new TCanvas("can","can",800,600);
    canvas->cd();
    TMultiGraph* mg = new TMultiGraph("mg","mg");

    if(!doContour)
    {
        canvas->SetRightMargin(0.2);
        hist2->SetContour(20);
        hist2->GetZaxis()->SetTitleOffset(1.2);
        hist2->Draw("COLZ");
        gPad->SetLogz(zVar.Contains("n_"));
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

            if(TMath::Abs(hist2->GetContourLevel(i) - limit) < delta)
            {
                delta = TMath::Abs(hist2->GetContourLevel(i) - limit);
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
                gc->GetXaxis()->SetLimits(hist2->GetXaxis()->GetXmin(),hist2->GetXaxis()->GetXmax());
                gc->GetYaxis()->SetRangeUser(hist2->GetYaxis()->GetXmin(),hist2->GetYaxis()->GetXmax());
                if(i==winner) closest.push_back(gc);
                if(i==0 && j==0) gc->Draw("AL");
                else gc->Draw("same");
                curv = (TGraph*)contLevel->After(curv); // Get Next graph
            }
        }

        for(int k=0; k<closest.size(); k++)
        {
            closest[k]->SetLineColor(kRed);
            if(k==0) closest[k]->SetTitle(TString::Itoa(mass/1000,10) + " TeV");
            else     closest[k]->SetTitle("");
            mg->Add(closest[k],"L");
            mg->Add(InvertMe(closest[k],true,false),"L");
            mg->Add(InvertMe(closest[k],true,true),"L");
            mg->Add(InvertMe(closest[k],false,true),"L");
            //if(k==0) closest[k]->Draw("AL");
            closest[k]->Draw("same");
        }

    }

    canvas->Update();

    TH2D* xsecLimitsPlane = options.Contains("doWidthMatching") && zVar.Contains("poleMass") ? GetLimitsPlane(hist2, mass) : new TH2D(); 

    TFile outFile(path,"recreate");
    mg->Write();
    hist2->Write();
    canvas->Write();
    xsecLimitsPlane->Write();
    outFile.Close();

    canvas->Print(path.ReplaceAll(".root",".pdf"),"pdf");

    return 0;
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
    double thresh = 1e-8;

    for(int yIndex=1; yIndex<=hist->GetNbinsY(); yIndex++)
    {
        for(int xIndex=1; xIndex<=hist->GetNbinsX(); xIndex++)
        {
            int thisBin = hist->GetBin(xIndex,yIndex);
            if(hist->GetBinContent(thisBin) < thresh)
            {
                //cout << "Offender at row " << xIndex << " and column " << yIndex << endl;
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

TH2D* GetLimitsPlane(TH2D* widthPlane, double mass)
{
    TString channel = "ll";
    TString type = "obs";

    TH2D* hist = (TH2D*)widthPlane->Clone("limitsPlane");
    hist->SetName("limitsPlane");
    hist->SetTitle("limitsPlane");
    hist->GetZaxis()->SetTitle("#sigma BR [fb] ("+type+")");

    double min = 999.;
    double max = -1.;

    //Fetch the TGraph2D storing limit information
    TString mapName = "limitMap_" + channel + "_inclSyst_" + type;
    TFile* mapFile = new TFile("data/LimitInterpolator.root","read");
    TGraph2D* map = (TGraph2D*)mapFile->Get(mapName);//->Clone();

    for(int yIndex=1; yIndex<=hist->GetNbinsY(); yIndex++)
    {
        for(int xIndex=1; xIndex<=hist->GetNbinsX(); xIndex++)
        {
            int thisBin = hist->GetBin(xIndex,yIndex);

            double width = widthPlane->GetBinContent(thisBin);
            double limit = map->Interpolate(mass,width);
            //cout << "The " << type << " limit in the " << channel << " channel " << mass << "GeV and " << width << "\% width is " << limit << "fb" << endl;
            if(limit<min) min = limit;
            if(limit>max) max = limit;

            hist->SetBinContent(thisBin,limit);
        }
    }

    mapFile->Close();

    hist->SetMinimum(min);
    hist->SetMaximum(max);

    return hist;
}

TH2D* DrawTuple(TNtupleD* tuple, TString xVar, TString yVar, TString zVar, double mass, TString cond)
{
    bool is_gTl_gTq_plane = xVar=="gTq" && yVar=="gTl" || xVar=="gTl" && yVar=="gTq";
    bool is_gf_gPhi_plane = xVar=="gPhi";

    TString massCond  = "(poleMass==" + TString::Format("%0.2f",mass) + ")";
    if(cond=="") cond = is_gTl_gTq_plane ? massCond + " && gPhi<0.0001 && gPhi>-0.0001": is_gf_gPhi_plane ?  massCond + " && TMath::Abs(gTq-gTl)<0.000001"  : "";

    double xMin = is_gTl_gTq_plane ? -0.005 : is_gf_gPhi_plane ? -0.015 : 0.;
    double xMax = is_gTl_gTq_plane ?  1.005 : is_gf_gPhi_plane ?  3.015 : 10.;
    double yMin = -0.005;
    double yMax =  1.005;

    //Draw ntuple
    int n = tuple->Draw(xVar+":"+yVar+":"+zVar, cond, "goff");
    if(n==0) cout << "empty!" << endl;

    TH2D* hist2 = new TH2D("hist2","hist2",101,xMin,xMax,101,yMin,yMax);

    hist2->GetXaxis()->SetTitle(xVar == "gTl" ? "lepton coupling g_{l}" : xVar == "gTq" ? "quark coupling g_{q}" : xVar == "gPhi" ? "Higgs and vector boson coupling g_{H}" : xVar);
    hist2->GetYaxis()->SetTitle(yVar == "gTq" ? "quark coupling g_{q}"  : is_gf_gPhi_plane ? "Fermion coupling g_{f}" : yVar == "gTl" ? "lepton coupling g_{l}" : yVar);
    hist2->GetZaxis()->SetTitle(zVar.Contains("n_") ? "#sigma BR [fb]" : zVar.Contains("width") ? "#Gamma/M_{Z'} [%]" : zVar);

    hist2->FillN(n,tuple->GetV1(),tuple->GetV2(),tuple->GetV3());

    PatchUp(hist2);

    return hist2;
}
