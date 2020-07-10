# DileptonReinterpretationProj

Code and inputs for interpolating dilepton (and lepton + MET) generic signal cross section limits at a given pole mass and width for reinterpreting into specific models.

To setup (if local, see notes in setup script):
```
source setup.sh
```
To run,
```
./build/LimitInterpolator -mass 1000 -width 2.5 -xsec 5.2          \
                          -channel ll -type obs                    \
                          -file output/LimitInterpolator_CL90.root \
                          -path output/result_DRP_ll_obs_150_CL90.root
```
Argument defaults & units (basic usage only specify first two or three):
- `-mass`: 4000. [GeV]
- `-width`: 3.0  [% pole mass]
- `-xsec`: -1.   [fb] (theory cross section at this point)
- `-channel`: 'll' ('ee', 'mm', and 'lnu' for W' limits)
- `-type`: 'obs' ('exp')
- `-file`: 'output/LimitInterpolator.root' (file containing TGraph2D limits to interpolate; will be created if missing)
- `-path`: 'output/result_DRP.root' (where to store output TNtupleD)

Example deployment:
- For a single point (requesting 90% CL limits) [scripts/runLimitInterpolator_CL90.sh](https://gitlab.cern.ch/atlas-phys/exot/lpx/dilepton/DileptonReinterpretationProj/-/blob/master/scripts/runLimitInterpolator_CL90.sh)
- For an array of model points: [scripts/runLimitInterpolator.py](https://gitlab.cern.ch/atlas-phys/exot/lpx/dilepton/DileptonReinterpretationProj/-/blob/master/scripts/runLimitInterpolator.py)
