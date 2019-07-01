/*
  KEY: TH2F	hwidth_ghgf_3000;1	xsec in (gf, gh)
  KEY: TH2F	hwidth_gqgl_3000_p0;1	width in (gq, gl)
  KEY: TH2F	hwidth_gqgl_3000_n559690;1	width in (gq, gl)
  KEY: TH2F	hxsec_ghgf_3000_0;1
  KEY: TH2F	hxsec_gqgl_3000_p0_0;1
  KEY: TH2F	hxsec_gqgl_3000_n559690_0;1
  KEY: TH2F	hxsec_ghgf_3000_1;1
  KEY: TH2F	hxsec_gqgl_3000_p0_1;1
  KEY: TH2F	hxsec_gqgl_3000_n559690_1;1
  KEY: TH2F	hwidth_ghgf_4000;1	xsec in (gf, gh)
  KEY: TH2F	hwidth_gqgl_4000_p0;1	width in (gq, gl)
  KEY: TH2F	hwidth_gqgl_4000_n559690;1	width in (gq, gl)
  KEY: TH2F	hxsec_ghgf_4000_0;1
  KEY: TH2F	hxsec_gqgl_4000_p0_0;1
  KEY: TH2F	hxsec_gqgl_4000_n559690_0;1
  KEY: TH2F	hxsec_ghgf_4000_1;1
  KEY: TH2F	hxsec_gqgl_4000_p0_1;1
  KEY: TH2F	hxsec_gqgl_4000_n559690_1;1
  KEY: TH2F	hwidth_ghgf_5000;1	xsec in (gf, gh)
  KEY: TH2F	hwidth_gqgl_5000_p0;1	width in (gq, gl)
  KEY: TH2F	hwidth_gqgl_5000_n559690;1	width in (gq, gl)
  KEY: TH2F	hxsec_ghgf_5000_0;1
  KEY: TH2F	hxsec_gqgl_5000_p0_0;1
  KEY: TH2F	hxsec_gqgl_5000_n559690_0;1
  KEY: TH2F	hxsec_ghgf_5000_1;1
  KEY: TH2F	hxsec_gqgl_5000_p0_1;1
  KEY: TH2F	hxsec_gqgl_5000_n559690_1;1
*/

void convertWpInputs()
{
    TFile* outfile = new TFile("data/coupling_enu_converted.root","recreate");
    TNtupleD* tuple = new TNtupleD("resultsTuple","resultsTuple","poleMass:width:massMin:massMax:n_truth:n_acc:n_reco:acc:eff:gTq:gTl:gPhi:plane");

    TFile* infile = new TFile("data/coupling_enu.root","read");
    if(!infile) cout << "It's not there!" << endl;

    for(int plane=0; plane<2; plane++)
    {
	for(int i=3; i<6; i++)
	{

            TString xsecName  = plane==0 ? "hxsec_gqgl_"+TString::Itoa(i,10)+"000_p0_1" : "hxsec_ghgf_"+TString::Itoa(i,10)+"000_1";
            TString widthName = plane==0 ? "hwidth_gqgl_"+TString::Itoa(i,10)+"000_p0"  : "hwidth_ghgf_"+TString::Itoa(i,10)+"000";

	    TH2F* xsecHist = (TH2F*)infile->Get(xsecName);
	    TH2F* widthHist = (TH2F*)infile->Get(widthName);

	    //xsecHist->Print();

	    for(int yIndex=1; yIndex<=xsecHist->GetNbinsY(); yIndex++)
	    {
		for(int xIndex=1; xIndex<=xsecHist->GetNbinsX(); xIndex++)
		{
		    int thisBin = xsecHist->GetBin(xIndex,yIndex);

		    double xsec  = xsecHist->GetBinContent(thisBin);
		    double width = widthHist->GetBinContent(thisBin);
                    double gTl   = xsecHist->GetXaxis()->GetBinCenter(yIndex);
                    double gTq   = plane==0 ? xsecHist->GetXaxis()->GetBinCenter(xIndex) : gTl;
                    double gPhi  = plane==0 ? 0 : xsecHist->GetXaxis()->GetBinCenter(xIndex);

                    //if(plane==0 && TMath::Abs(gTl-gTq)<0.00001 ) continue;
                    //if(plane==1 && gPhi<0.0001 ) continue;

		    vector<double> fill = {i*1000.,width,-1,-1,-1,xsec,-1,-1,-1,gTq,gTl,gPhi,1.*plane};

                    tuple->Fill(&fill[0]);
		}
	    }
	}
    }

    outfile->cd();
    tuple->Write();
    outfile->Close();

}
