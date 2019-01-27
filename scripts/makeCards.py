### Prepare plot config cards for external plotting utility https://gitlab.cern.ch/edreyer/canvascleaner

import os

indir="output/"
outdir="output/"
basename="merged_HVT_el_result_nokFactor_doWidthMatching"
#basename="merged_HVT_el_result_nokFactor"
planes={"gTl_gPhi","gTl_gTq"}
masses=["3000","4000","5000"]
channels=["ee","mm","ll"]
limits=["exp","obs"]
channellabel={
              "ee": "ee",
              "mm": "#mu#mu",
              "ll": "ll",
             }
limitlabel={
            "obs": "Observed",
            "exp": "Expected",
           }
titlex={
        "gTl_gPhi": "Higgs and vector boson coupling g_{H}",
        "gTl_gTq": "Quark coupling g_{q}",
       }
titley={
        "gTl_gPhi": "Fermion coupling g_{f}",
        "gTl_gTq": "Lepton coupling g_{l}",
       }
minx={
        "gTl_gPhi": -3.,
        "gTl_gTq": "-1.",
     }
maxx={
        "gTl_gPhi": 3.,
        "gTl_gTq": "1.",
     }
title={
           "3000": "3 TeV",
           "4000": "4 TeV",
           "5000": "5 TeV",
      }
linecolor={
           "3000": 4,
           "4000": 6,
           "5000": 2,
          }
linestyle={
           "3000": 2,
           "4000": 9,
           "5000": 1,
          }
modelAx={
        "gTl_gPhi": 0.45,
        "gTl_gTq": 0.3,
       }
modelAy={
        "gTl_gPhi": 0.3,
        "gTl_gTq": 0.3,
       }
modelBx={
        "gTl_gPhi": 0.21,
        "gTl_gTq": -1.,
       }
modelBy={
        "gTl_gPhi": 0.6,
        "gTl_gTq": -1.,
       }

for channel in channels:
    for plane in planes:
        for mass in masses:
            for limit in limits:

                card="HVT_%s_%s_%s_%s_%s.dat" % (basename,plane,mass,channel,limit)

                f=open(outdir + card,"w+")

                #f.write("file: %smakeHVTPlanes_limitCurves_%s_inclSyst_%sLimit_3.000000_%s_%s.root\n" % (indir+"HVTPlanes_"+plane+"/",channel,limit,mass,plane))
                f.write("file: %scontour_%s_%s_%s_%s_%s.root\n" % (indir,basename,plane,mass,channel,limit))
                f.write("name: mg\n")
                #f.write("title: %s\n" % (title[mass]))
                f.write("titlex: %s\n" % (titlex[plane]))
                f.write("titley: %s\n" % (titley[plane]))
                f.write("minx: %s\n" % (minx[plane]))
                f.write("maxx: %s\n" % (maxx[plane]))
                f.write("miny: -1.\n")
                f.write("maxy: 1.\n")
                f.write("logy: 0\n")
                f.write("logx: 0\n")
                f.write("linecolor: %s\n" % linecolor[mass])
                f.write("linestyle: %s\n" % linestyle[mass])
                f.write("linewidth: 3\n")
                f.write("atlas:  Internal\n")
                f.write("atlasx: 0.19\n")
                f.write("atlasy: 0.88\n")

                f.write("legendminx:    %s\n" % ("0.22" if plane=="gTl_gTq" else "0.22"))
                f.write("legendmaxx:    %s\n" % ("0.42" if plane=="gTl_gTq" else "0.70")) 
                f.write("legendminy:    %s\n" % ("0.20" if plane=="gTl_gTq" else "0.17"))
                f.write("legendmaxy:    %s\n" % ("0.35" if plane=="gTl_gTq" else "0.27"))
                f.write("legendcolumns: %s\n" % ("1"    if plane=="gTl_gTq" else "3"))

		f.write("latex:         #sqrt{s} = 13 TeV\n")
		f.write("latexx:        0.19\n")
		f.write("latexy:        0.82\n")
		f.write("sublatex:      Z'_{HVT}#rightarrow %s\n" % (channellabel[channel]))
		f.write("sublatexx:     0.77\n")
		f.write("sublatexy:     0.82\n")
		f.write("subsublatex:   %s\n" % limitlabel[limit])
		f.write("subsublatexx:  0.77\n")
		f.write("subsublatexy:  0.89\n")
		f.write("subsubsubsublatex:   %s\n" % ("g_{H}= 0" if plane=="gTl_gTq" else ""))
		f.write("subsubsubsublatexx:  0.77\n")
		f.write("subsubsubsublatexy:  0.25\n")
                f.write("subsubsubsubsublatex:   %s\n" % ("140 fb^{-1}" if plane=="gTl_gTq" else ", 140 fb^{-1}"))
                f.write("subsubsubsubsublatexx:  %s\n" % ("0.19"        if plane=="gTl_gTq" else "0.35"))
                f.write("subsubsubsubsublatexy:  %s\n" % ("0.76"        if plane=="gTl_gTq" else "0.82"))

                #else if(plane=="gTl_gPhi")

                #f.write("latex:         #sqrt{s} = 13 TeV\n")
                #f.write("latexx:        0.2\n")
                #f.write("latexy:        0.79\n")
                #f.write("sublatex:      Z'_{HVT}#rightarrow %s\n" % (channellabel[channel]))
                #f.write("sublatexx:     0.2\n")
                #f.write("sublatexy:     0.63\n")
                #f.write("subsublatex:   %s\n" % limitlabel[limit])
                #f.write("subsublatexx:  0.77\n")
                #f.write("subsublatexy:  0.87\n")
                #f.write("subsubsublatex:   140 #f.^{-1}\n")
                #f.write("subsubsublatexx:  0.2\n")
                #f.write("subsubsublatexy:  0.71\n")
                #f.write("subsubsubsublatex:   %s\n" % "g_{H}=0" i#f.plane=="gTl_gTq" else "")
                #f.write("subsubsubsublatexx:  0.2\n")
                #f.write("subsubsubsublatexy:  0.55\n")

                #f.write("subsubsublatex:   A\n")
                #f.write("subsubsublatexx:  %s\n" % modelAx[plane])
                #f.write("subsubsublatexy:  %s\n" % modelAy[plane])
                #f.write("subsubsubsublatex:   B\n")
                #f.write("subsubsubsublatexx:  %s\n" % modelBx[plane])
                #f.write("subsubsubsublatexy:  %s\n" % modelBy[plane])
                                        
                f.close()
