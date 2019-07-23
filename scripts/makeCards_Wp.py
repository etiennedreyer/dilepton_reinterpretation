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
                #f.write("title: %s\n" % (title[mass]))
                f.write("titlex: %s\n" % (titlex[plane]))
                f.write("titley: %s\n" % (titley[plane]))
                f.write("titlesizex: 0.05\n")
                f.write("titlesizey: 0.05\n")
                f.write("labelsizex: 0.045\n")
                f.write("labelsizey: 0.045\n")
                f.write("titleoffsetx: 1.4\n")
                f.write("titleoffsety: 1.2\n")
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
                f.write("atlasx: 0.19\n")
                f.write("atlasy: 0.88\n")

                f.write("legendminx:    %s\n" % ("0.18" if plane=="gTl_gTq" else "0.18"))
                f.write("legendmaxx:    %s\n" % ("0.4" if plane=="gTl_gTq" else "0.9")) 
                f.write("legendminy:    %s\n" % ("0.17" if plane=="gTl_gTq" else "0.17"))
                f.write("legendmaxy:    %s\n" % ("0.36" if plane=="gTl_gTq" else "0.27"))
                f.write("legendcolumns: %s\n" % ("1"    if plane=="gTl_gTq" else "3"))
                f.write("legendmargin:  0.5\n")

		f.write("latex:         #sqrt{s} = 13 TeV\n")
		f.write("latexx:        0.19\n")
		f.write("latexy:        0.82\n")
                if(doZpWpOverlay): f.write("sublatex:      #color[8]{W'_{HVT}#rightarrow %s}\n" % (channellabel[channel]))
                else:              f.write("sublatex:      W'_{HVT}#rightarrow %s\n"           % (channellabel[channel]))
		f.write("sublatexx:     0.77\n")
		f.write("sublatexy:     0.82\n")
		f.write("subsublatex:   %s\n" % limitlabel[limit])
		f.write("subsublatexx:  0.77\n")
		f.write("subsublatexy:  0.89\n")
		f.write("subsubsubsublatex:   %s\n" % ("g_{h}= 0" if plane=="gTl_gTq" else ""))
		f.write("subsubsubsublatexx:  0.77\n")
		f.write("subsubsubsublatexy:  0.25\n")
                f.write("subsubsubsubsublatex:   %s\n" % ("139 fb^{-1}" if plane=="gTl_gTq" else ", 139 fb^{-1}"))
                f.write("subsubsubsubsublatexx:  %s\n" % ("0.19"        if plane=="gTl_gTq" else "0.35"))
                f.write("subsubsubsubsublatexy:  %s\n" % ("0.76"        if plane=="gTl_gTq" else "0.82"))

                if(doZpWpOverlay):
                    f.write("subsubsubsubsubsublatex:      #color[4]{Z'_{HVT} #rightarrow %s}\n" % (channellabel['ll']))
		    f.write("subsubsubsubsubsublatexx:     %s\n" % ("0.77" if plane=="gTl_gTq" else "0.6"))
		    f.write("subsubsubsubsubsublatexy:     %s\n" % ("0.76" if plane=="gTl_gTq" else "0.82"))

                    if(plane=="gTl_gTq"):
                        f.write("tlineminx:    0.197\n")
                        f.write("tlineminy:    0.318\n")
                        f.write("tlinemaxx:    0.275\n")
                        f.write("tlinemaxy:    0.318\n")
                        f.write("tlinecolor:   4\n")
                        f.write("tlinestyle:   %s\n" % linestyle["3000"])
                        f.write("tlinewidth:   3\n")

                        f.write("subtlineminx:    0.196\n")
                        f.write("subtlineminy:    0.256\n")
                        f.write("subtlinemaxx:    0.276\n")
                        f.write("subtlinemaxy:    0.256\n")
                        f.write("subtlinecolor:   4\n")
                        f.write("subtlinestyle:   %s\n" % linestyle["4000"])
                        f.write("subtlinewidth:   3\n")

                        f.write("subsubtlineminx:    0.196\n")
                        f.write("subsubtlineminy:    0.192\n")
                        f.write("subsubtlinemaxx:    0.276\n")
                        f.write("subsubtlinemaxy:    0.192\n")
                        f.write("subsubtlinecolor:   4\n")
                        f.write("subsubtlinestyle:   %s\n" % linestyle["5000"])
                        f.write("subsubtlinewidth:   3\n")

                    else:
                        f.write("tlineminx:    0.198\n")
                        f.write("tlineminy:    0.21\n")
                        f.write("tlinemaxx:    0.278\n")
                        f.write("tlinemaxy:    0.21\n")
                        f.write("tlinecolor:   4\n")
                        f.write("tlinestyle:   %s\n" % linestyle["3000"])
                        f.write("tlinewidth:   3\n")

                        f.write("subtlineminx:    0.438\n")
                        f.write("subtlineminy:    0.21\n")
                        f.write("subtlinemaxx:    0.518\n")
                        f.write("subtlinemaxy:    0.21\n")
                        f.write("subtlinecolor:   4\n")
                        f.write("subtlinestyle:   %s\n" % linestyle["4000"])
                        f.write("subtlinewidth:   3\n")

                        f.write("subsubtlineminx:    0.678\n")
                        f.write("subsubtlineminy:    0.21\n")
                        f.write("subsubtlinemaxx:    0.762\n")
                        f.write("subsubtlinemaxy:    0.21\n")
                        f.write("subsubtlinecolor:   4\n")
                        f.write("subsubtlinestyle:   %s\n" % linestyle["5000"])
                        f.write("subsubtlinewidth:   3\n")

                f.close()
