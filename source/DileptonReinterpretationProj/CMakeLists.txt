cmake_minimum_required( VERSION 3.2 )

project( DileptonReinterpretationProj )

#May need to add MathMore in future for advanced math functions
find_package( ROOT REQUIRED COMPONENTS Graf Gpad Hist RIO Tree )

#Uncomment the following for use with a local ROOT install
include(${ROOT_USE_FILE})

include_directories( ${ROOT_INCLUDE_DIRS} )

link_libraries( ${ROOT_LIBRARIES} ${ROOT_ROOFIT_LIBRARY} ${ROOT_ROOSTATS_LIBRARY} )

add_executable( MakeHVTPlane MakeHVTPlane.cxx )
