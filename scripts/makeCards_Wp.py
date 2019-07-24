### Prepare plot config cards for external plotting utility https://gitlab.cern.ch/edreyer/canvascleaner

import os

indir="output/"
outdir="output/"
#basename="coupling_enu_converted"
basename="coupling_enu_converted_doWidthMatching"
doZpWpOverlay=False
planes={"gTl_gPhi","gTl_gTq"}
masses=["3000","4000","5000"]
channels=["lnu"]
limits=["exp","obs"]
lamy = 1. #scale canvas in y
if(doZpWpOverlay): lamy = 1.1
channellabel={
              "ee": "ee",
              "mm": "#mu#mu",
              "ll": "ll",
              "lnu": "l#nu"
             }
limitlabel={
            "obs": "Observed",
            "exp": "Expected",
           }
titlex={
        "gTl_gPhi": "Higgs and vector boson coupling g_{h}",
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
           "5000": 1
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
                f.write("file: %sHVT_contour_%s_%s_%s_%s_%s.root\n" % (indir,basename,plane,mass,channel,limit))
                f.write("name: mg\n")
                if(doZpWpOverlay):
                    f.write("canvasx:      800\n")
                    f.write("canvasy:      %s\n" % str(600*lamy))
                #f.write("title: %s\n" % (title[mass]))
                f.write("titlex: %s\n" % (titlex[plane]))
                f.write("titley: %s\n" % (titley[plane]))
                f.write("titlesizex:   %s\n" % str(0.05/lamy))
                f.write("titlesizey:   %s\n" % str(0.05/lamy))
                f.write("labelsizex:   %s\n" % str(0.045/lamy))
                f.write("labelsizey:   %s\n" % str(0.045/lamy))
                f.write("titleoffsetx: %s\n" % str(1.4/lamy))
                f.write("titleoffsety: 1.2\n")
                f.write("marginbottom: %s\n" % str(0.16/lamy))
                f.write("margintop:    %s\n" % str((lamy - 1. + 0.05)/lamy))
                f.write("minx: %s\n" % (minx[plane]))
                f.write("maxx: %s\n" % (maxx[plane]))
                f.write("miny: -1.\n")
                f.write("maxy: 1.\n")
                f.write("logy: 0\n")
                f.write("logx: 0\n")
                f.write("linecolor: %s\n" % ("8" if doZpWpOverlay else linecolor[mass]))
                f.write("linestyle: %s\n" % linestyle[mass])
                f.write("linewidth: 3\n")
                f.write("atlas:  Internal\n")
                f.write("atlassize: %s\n" % str(0.05/lamy))
                f.write("atlasx: 0.19\n")
                f.write("atlasy: %s\n" % str(0.88/lamy))

                f.write("legendminx:     %s\n" % ("0.18" if plane=="gTl_gTq" else "0.18"))
                f.write("legendmaxx:     %s\n" % ("0.4" if plane=="gTl_gTq" else "0.9")) 
                f.write("legendminy:     %s\n" % (str(0.17/lamy) if plane=="gTl_gTq" else str(0.17/lamy)))
                f.write("legendmaxy:     %s\n" % (str(0.36/lamy) if plane=="gTl_gTq" else str(0.27/lamy)))
                f.write("legendcolumns:  %s\n" % ("1"    if plane=="gTl_gTq" else "3"))
                f.write("legendmargin:   0.5\n")
                f.write("legendtextsize: %s\n" % str(0.04/lamy))

		f.write("latex:         #scale[%s]{#sqrt{s} = 13 TeV}\n" % str(1./lamy))
		f.write("latexx:        0.19\n")
		f.write("latexy:        %s\n" % str(0.82/lamy))
                if(doZpWpOverlay):
                    f.write("sublatex:      #scale[%s]{#color[8]{W'_{HVT}#rightarrow %s}}  #scale[%s]{arXiv:1906.05609}\n" % (str(1./lamy), channellabel[channel], str(0.7/lamy)))
                    f.write("sublatexx:     0.19\n")
                    f.write("sublatexy:     %s\n" % str(1./lamy))
                else:
                    f.write("sublatex:      W'_{HVT}#rightarrow %s\n"           % (channellabel[channel]))
		    f.write("sublatexx:     0.77\n")
		    f.write("sublatexy:     %s\n" % str(0.82/lamy))
		f.write("subsublatex:   #scale[%s]{%s}\n" % (str(1./lamy),limitlabel[limit]))
		f.write("subsublatexx:  0.77\n")
		f.write("subsublatexy:  %s\n" % str(0.89/lamy))
		f.write("subsubsubsublatex:   #scale[%s]{%s}\n" % (str(1./lamy), "g_{h}= 0" if plane=="gTl_gTq" else ""))
		f.write("subsubsubsublatexx:  0.77\n")
		f.write("subsubsubsublatexy:  %s\n" % str(0.25/lamy))
                f.write("subsubsubsubsublatex:   #scale[%s]{%s}\n" % (str(1./lamy), "139 fb^{-1}" if plane=="gTl_gTq" else ", 139 fb^{-1}"))
                f.write("subsubsubsubsublatexx:  %s\n" % ("0.19"        if plane=="gTl_gTq" else "0.35"))
                f.write("subsubsubsubsublatexy:  %s\n" % (str(0.76/lamy)       if plane=="gTl_gTq" else str(0.82/lamy)))

                if(doZpWpOverlay):
                    f.write("subsubsubsubsubsublatex:      #scale[%s]{#color[4]{Z'_{HVT} #rightarrow %s}}  #scale[%s]{PLB 796 (2019) 68}\n" % (str(1./lamy), channellabel['ll'], str(0.7/lamy)))
		    f.write("subsubsubsubsubsublatexx:     %s\n" % ("0.6" if plane=="gTl_gTq" else "0.6"))
		    f.write("subsubsubsubsubsublatexy:     %s\n" % (str(1./lamy) if plane=="gTl_gTq" else str(1./lamy)))

                    if(plane=="gTl_gTq"):
                        f.write("tlineminx:    0.1975\n")
                        f.write("tlineminy:    %s\n" % str(0.318/lamy))
                        f.write("tlinemaxx:    0.273\n")
                        f.write("tlinemaxy:    %s\n" % str(0.318/lamy))
                        f.write("tlinecolor:   4\n")
                        f.write("tlinestyle:   %s\n" % linestyle["3000"])
                        f.write("tlinewidth:   3\n")

                        f.write("subtlineminx:    0.196\n")
                        f.write("subtlineminy:    %s\n" % str(0.256/lamy))
                        f.write("subtlinemaxx:    0.274\n")
                        f.write("subtlinemaxy:    %s\n" % str(0.256/lamy))
                        f.write("subtlinecolor:   4\n")
                        f.write("subtlinestyle:   %s\n" % linestyle["4000"])
                        f.write("subtlinewidth:   3\n")

                        f.write("subsubtlineminx:    0.196\n")
                        f.write("subsubtlineminy:    %s\n" % str(0.192/lamy))
                        f.write("subsubtlinemaxx:    0.274\n")
                        f.write("subsubtlinemaxy:    %s\n" % str(0.192/lamy))
                        f.write("subsubtlinecolor:   4\n")
                        f.write("subsubtlinestyle:   %s\n" % linestyle["5000"])
                        f.write("subsubtlinewidth:   3\n")

                    else:
                        f.write("tlineminx:    0.198\n")
                        f.write("tlineminy:    %s\n" % str(0.21/lamy))
                        f.write("tlinemaxx:    0.278\n")
                        f.write("tlinemaxy:    %s\n" % str(0.21/lamy))
                        f.write("tlinecolor:   4\n")
                        f.write("tlinestyle:   %s\n" % linestyle["3000"])
                        f.write("tlinewidth:   3\n")

                        f.write("subtlineminx:    0.438\n")
                        f.write("subtlineminy:    %s\n" % str(0.21/lamy))
                        f.write("subtlinemaxx:    0.518\n")
                        f.write("subtlinemaxy:    %s\n" % str(0.21/lamy))
                        f.write("subtlinecolor:   4\n")
                        f.write("subtlinestyle:   %s\n" % linestyle["4000"])
                        f.write("subtlinewidth:   3\n")

                        f.write("subsubtlineminx:    0.678\n")
                        f.write("subsubtlineminy:    %s\n" % str(0.21/lamy))
                        f.write("subsubtlinemaxx:    0.762\n")
                        f.write("subsubtlinemaxy:    %s\n" % str(0.21/lamy))
                        f.write("subsubtlinecolor:   4\n")
                        f.write("subsubtlinestyle:   %s\n" % linestyle["5000"])
                        f.write("subsubtlinewidth:   3\n")

                f.close()
