import sys
import os

acceptance = 0.

in_acc = open(sys.argv[1],"r")

i = 0
for line in in_acc: 
  print line 
  if (i == 0): acceptance = float(line)
  i += 1
  
print "Total xsec:",float(sys.argv[6])
print "Acceptance:",acceptance
print "Fiduc xsec:",(acceptance * float(sys.argv[6]))

theCmd = "./build/LimitInterpolator -channel " + sys.argv[2] + " -type " + sys.argv[3] + " -path output/result_DRP_" + sys.argv[3] + ".root -mass " + sys.argv[4] + " -width " + str(float(sys.argv[5]) * 100.) + " -xsec " + str((acceptance * float(sys.argv[6])))

print "Command:   ",theCmd
print

os.system(theCmd)

#f = open("runRECAST.sh","w+")

#f.write("./build/LimitInterpolator -channel " + sys.argv[2] + " -type " + sys.argv[3] + " -path output/result_DRP_" + sys.argv[3] + ".root -mass " + sys.argv[4] + " -width " + str(float(sys.argv[5]) * 100.) + " -xsec " + str((acceptance * float(sys.argv[6]))))

#f.close()
