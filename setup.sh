setupATLAS
lsetup "root 6.14.04-x86_64-slc6-gcc62-opt"
asetup AnalysisBase,21.2.51,here

#Build the project
mkdir -p build output
cd build
rm CMakeCache.txt
#If using local install, use the following line instead:
cmake ../source/DileptonReinterpretationProj
#cmake ../source
make

cd ..
