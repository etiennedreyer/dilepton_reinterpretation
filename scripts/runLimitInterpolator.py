import os

script="scripts/runLimitInterpolator.sh"
channels=["ee","mm","ll"]
limitTypes=["exp","obs"]
#masses=["3000","4000","5000"]
#widths=["0.5","1","1.5","2.","2.5","3.","3.5","4.","4.5","5","5.5","6","6.5","7","7.5","8","8.5","9","9.5","10"]
xsec="0."

script="scripts/runLimitInterpolator.sh"
f=open(script,"w+")

for channel in channels:
    for limitType in limitTypes:

        f.write("\n./build/LimitInterpolator \\\n")
        f.write("-channel %s -type %s \\\n" % (channel,limitType))
        f.write("-path output/result_DRP_%s_%s.root \\\n" % (channel,limitType))

        for mass in range(1000,5000,50):
            for width in range(5,101,5):

                f.write("-mass %s -width %s -xsec %s \\\n" % (mass, width/10., xsec))

os.system("echo \"source %s\"" % script)
