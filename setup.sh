setupATLAS
lsetup root
asetup AnalysisBase,21.2.27,here

#Build the project
mkdir -p build output
cd build
rm CMakeCache.txt
#If using local install, use the following line instead:
cmake ../source/DileptonReinterpretationProj
#cmake ../source
make

cd ..
