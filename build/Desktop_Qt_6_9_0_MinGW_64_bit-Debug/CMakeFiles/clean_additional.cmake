# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "ArchaeologicalArtifactsInventory_autogen"
  "ArtifactTests_autogen"
  "CMakeFiles\\ArchaeologicalArtifactsInventory_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ArchaeologicalArtifactsInventory_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\ArtifactTests_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ArtifactTests_autogen.dir\\ParseCache.txt"
  )
endif()
