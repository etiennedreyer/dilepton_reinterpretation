#include "AtlasStyle.C"
#include "AtlasLabels.C"

vector<double> GetVectorFromTuple(TNtupleD*, TString, TString, bool clean = false);

void AddColorPalette(TCanvas* can, TString title, double min, double max);

void OverlayLimits(std::string inFileStr="output/result_DRP_ll_exp.root",std::string outFileStr="output/overlayLimits_ll_exp.root")
{

SetAtlasStyle();

gStyle->SetPalette(kRainBow);

TString inFile = inFileStr;
TString outFile = outFileStr;
TString outPdf = outFile; outPdf.ReplaceAll(".root","");

bool isWp = inFile.Contains("lnu"); //decide whether these are W' or Z' inputs

TFile* file = new TFile(inFile,"read");
TString tupleName = "reinterpretation";
TString drawCond = "mass==mass";

TString frameVar = "width";
TString xVar = "mass";
TString yVar = "limit";
TString zVar = "width";

TString mediatorLabel = inFile.Contains("lnu") ? "W'" : "Z'";

TString xTitle = "m_{" + mediatorLabel + "} [GeV]";
TString yTitle = "#sigma_{fid} BR [fb]";
TString zTitle = "#Gamma / m_{" + mediatorLabel + "} [%]";

double frameMin = -999;
double frameMax = -999;
int frameStep = 1;
double xMin = isWp ? 0     : 250;
double xMax = isWp ? 6000  : 6000;
double yMin = isWp ? 1e-2  : 1e-2 ;
double yMax = isWp ? 2000. : 45;
double zMin = -999; //ee
double zMax = -999; //ee

double epsilon = 0.0001;

bool oneCanvas = true; //overlay all the plots on one canvas
bool overlay = true; //overlay 1D graphs in zVar

if(!file->Get(tupleName)) return 0;

TNtupleD* tuple = (TNtupleD*)file->Get(tupleName)->Clone();

//Find frameVar parameter space
if(frameMin>-900) drawCond += " && (" + frameVar + " > " + TString::Format("%.6f",frameMin) + ")";
if(frameMax>-900) drawCond += " && (" + frameVar + " < " + TString::Format("%.6f",frameMax) + ")";
vector<double> frameVar_unique = GetVectorFromTuple(tuple, frameVar, drawCond, true);

//Find xVar parameter space
vector<double> xVar_unique = GetVectorFromTuple(tuple, xVar, drawCond, true);
if(xMin<-900) xMin = xVar_unique[0];
if(xMax<-900) xMax = xVar_unique[xVar_unique.size()-1];

//Find yVar parameter space
vector<double> yVar_unique = GetVectorFromTuple(tuple, yVar, drawCond, true);
if(yMin<-900 && yVar!="") yMin = yVar_unique[0];
if(yMax<-900 && yVar!="") yMax = yVar_unique[yVar_unique.size()-1];

//Find zVar parameter space
vector<double> zVar_unique = GetVectorFromTuple(tuple, zVar, drawCond, true);
if(zMin<-900 && zVar!="") zMin = zVar_unique[0];
if(zMax<-900 && zVar!="") zMax = zVar_unique[zVar_unique.size()-1];

gStyle->SetNumberContours(frameVar_unique.size()-1);

TCanvas* canvas = new TCanvas("can","can",800,600);

canvas->SetRightMargin(0.2);
TMultiGraph* mg = new TMultiGraph("mg_plot4D","mg_plot4D");

for(int t=0; t<frameVar_unique.size(); t+=frameStep)
{
    if(!oneCanvas && canvas!=NULL) canvas->Clear();

    TString frameCond = "(" + frameVar + ">" + TString::Format("%.6f",frameVar_unique[t]-epsilon) + ") && (" + frameVar + "<" + TString::Format("%.6f",frameVar_unique[t]+epsilon) + ")";

    int n=0;

    if(xVar!="" && yVar!="" && zVar!="" && overlay)
    {
        //TMultiGraph* mg = new TMultiGraph();
        mg->SetTitle("");//yVar + " versus " + xVar + " for " + frameVar + " = " + TString::Format("%.4f",frameVar_unique[t]));

        for(int curve=0; curve<(int)zVar_unique.size(); curve++)
        {
            TString curveCond = "(" + zVar + ">" + TString::Format("%.6f",zVar_unique[curve]-epsilon) + ") && (" + zVar + "<" + TString::Format("%.6f",zVar_unique[curve]+epsilon) + ")";
            n = tuple->Draw(xVar+":"+yVar, drawCond + " && " + frameCond + " && " + curveCond , "goff");

            if(n>0)
            {
                TGraph* mgDweller = new TGraph();
                //double xArray[n] = *tuple->GetV1();
                //double yArray[n] = *tuple->GetV2();
                
                vector<double> xVec;//(*tuple->GetV1(),*tuple->GetV1() + sizeof *tuple->GetV1() / sizeof tuple->GetV1()[0]);
                vector<double> yVec;//(*tuple->GetV2(),*tuple->GetV2() + sizeof *tuple->GetV2() / sizeof tuple->GetV2()[0]);

                for(int k=0;k<n;k++){xVec.push_back(tuple->GetV1()[k]); yVec.push_back(tuple->GetV2()[k]);}

                //xVec = Sort(xVec,yVec,true);
                //yVec = Sort(xVec,yVec,false);

                *mgDweller = TGraph(n,&xVec[0],&yVec[0]);
                mgDweller->SetLineColor(gStyle->GetColorPalette(curve*gStyle->GetNumberOfColors()/zVar_unique.size()));
                mgDweller->SetMarkerColor(gStyle->GetColorPalette(curve*gStyle->GetNumberOfColors()/zVar_unique.size()));
                mgDweller->SetMarkerStyle(20);
                mgDweller->SetMarkerSize(0.7);
                mgDweller->SetLineStyle(inFile.Contains("exp") ? 2 : 1);
                mgDweller->Sort();
                mg->Add((TGraph*)mgDweller->Clone(),"AL");
                delete mgDweller;
            }
        }

       mg->GetXaxis()->SetMoreLogLabels(true);
       mg->GetXaxis()->SetNoExponent(true);
       mg->GetXaxis()->SetTitle(xTitle);
       mg->GetXaxis()->SetLimits(xMin,xMax);
       mg->GetYaxis()->SetTitle(yTitle);
       mg->GetYaxis()->SetRange(TMath::Abs(yMin),yMax);
       mg->GetYaxis()->SetRangeUser(TMath::Abs(yMin),yMax);

       gPad->SetLogx(!isWp ? true : false);
       gPad->SetLogy(true);

       mg->GetHistogram()->SetTitle("");//yVar + " versus " + xVar + " for " + frameVar + " = " + TString::Format("%.4f",frameVar_unique[t]));

       TString extension = t==0 ? ".pdf(" : t+frameStep>=frameVar_unique.size() ? ".pdf)" : ".pdf";
       //if(!oneCanvas) canvas->Print(outPdf+extension,"pdf");
       //if(!oneCanvas) delete mg;
    }

}

mg->Draw("A");
AddColorPalette(canvas,zTitle,zMin,zMax);

ATLASLabel(0.2,0.87,"Internal");

TLatex latex;
latex.SetTextFont(42);
latex.SetTextColor(1);
latex.SetTextSize(0.045);

TString channelLabel  = inFile.Contains("ll")  ? "ll" : inFile.Contains("ee") ? "ee" : inFile.Contains("mm") ? "#mu#mu" : inFile.Contains("lnu") ? "l#nu" : "";

latex.DrawLatexNDC(0.5, 0.87, "#sqrt{s} = 13 TeV, 139 fb^{-1}");
latex.DrawLatexNDC(0.67,0.79, mediatorLabel + "#rightarrow " + channelLabel);

canvas->Print(outFile,"root");
canvas->Print(outPdf+".pdf","pdf");

exit(0);

}

vector<double> GetVectorFromTuple(TNtupleD* tuple, TString var, TString cond, bool clean)
{
    vector<double> vec;

    int n = tuple->Draw(var,cond,"goff");

    if(n>0 && var!="")
    {
        double *array = new double[n];

        array = tuple->GetV1();

        vec.insert(vec.end(), &array[0], &array[n-1]);

        if(clean)
        {
            sort( vec.begin(), vec.end() );

            vec.erase( unique( vec.begin(), vec.end() ), vec.end() );

            cout << "The variable " << var << " contains " << vec.size() << " unique entries" << endl;
        }
    }
    else cout << "returning empty vector!" << endl;

    return vec;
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
