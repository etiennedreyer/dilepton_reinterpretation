import os

script="scripts/runLimitInterpolator_Wp.sh"
channels=["lnu"]
limitTypes=["obs"]
windows=["1","2","3","4"]
massStep={
          "1" : 10,
          "2" : 20,
          "3" : 20,
          "4" : 50,
         }
massMin={
          "1" : 150,
          "2" : 750,
          "3" : 2000,
          "4" : 4000,
        }
massMax={
          "1" : 750,
          "2" : 2000,
          "3" : 4000,
          "4" : 6000,
        }
#masses=["3000","4000","5000"]
#widths=["0.5","1","1.5","2.","2.5","3.","3.5","4.","4.5","5","5.5","6","6.5","7","7.5","8","8.5","9","9.5","10"]
xsec="0."

f=open(script,"w+")

for channel in channels:
    for limitType in limitTypes:

        hadd="hadd -f output/result_DRP_%s_%s_Wp.root " % (channel,limitType)

        for window in windows:

            path="output/result_DRP_%s_%s_%s_%s_Wp.root" % (channel,limitType,massMin[window],massMax[window])
            hadd = hadd + " " + path

	    f.write("\n./build/LimitInterpolator \\\n")
	    f.write("-channel %s -type %s \\\n" % (channel,limitType))
            f.write("-file output/LimitInterpolator_Wp.root \\\n")
	    f.write("-path %s \\\n" % path)

	    for mass in range(massMin[window],massMax[window],massStep[window]):
		for width in range(10,150,5):

		    f.write("-mass %s -width %s -xsec %s \\\n" % (mass, width/10., xsec))

        f.write("\n%s \n" % hadd)

os.system("echo \"source %s\"" % script)
