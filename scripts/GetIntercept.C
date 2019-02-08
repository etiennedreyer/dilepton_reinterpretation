void GetIntercept(std::string fileArg, std::string nameArg)
{
    //y = mx + b
    double m=1.;
    double b=0;

    //TFile file("output/HVT_merged_HVT_el_result_nokFactor_doWidthMatching_gTl_gTq_3000_ll_obs.root","read");
    //TGraph* graph = (TGraph*)file.Get("graph_0_0_0");

    TFile file(TString(fileArg),"read");
    TGraph* graph = (TGraph*)file.Get(TString(nameArg));

    double x_min = 9999.;
    double y_min = 9999.;
    double shouldBeZero_min = 9999.;

    for(double x=0; x<1.; x+=0.000001)
    {
	double y = graph->Eval(x);
        double shouldBeZero = TMath::Abs(y - m*x - b);

        if(shouldBeZero < shouldBeZero_min)
        {
            x_min = x;
            y_min = y;
            shouldBeZero_min = shouldBeZero;
        } 
    }

    std::cout << "Minimum value of |y-mx-b| for m=" << m << " and b=" << b << " on graph called " << graph->GetTitle() <<  " is " << shouldBeZero_min << " at (x,y) = (" << x_min << ", " << y_min << ")" << std::endl;

    exit(0);
}
