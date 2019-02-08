void GetClosestApproach(std::string fileArg, std::string nameArg)
{
    double a=0;
    double b=0;

    TFile file(TString(fileArg),"read");
    TGraph* graph = (TGraph*)file.Get(TString(nameArg));

    double x_min = 9999.;
    double y_min = 9999.;
    double distance_min = 9999.;

    //Getting closest approach to point a,b:
    std::cout << "x,y,distance" << std::endl;

    for(double x=0; x<1.; x+=0.0001)
    {
	double y = graph->Eval(x);
        double dx = a-x;
        double dy = b-y;
        double distance = TMath::Sqrt(dx*dx + dy*dy);

        if(distance < distance_min)
        {
            x_min = x;
            y_min = y;
            distance_min = distance;
        } 
    }

    std::cout << "Minimum distance to point (" << a << "," << b << ") on graph called " << graph->GetTitle() <<  " is at (x,y)=("  << x_min << ", " << y_min << ")" << std::endl;

    exit(0);
}
