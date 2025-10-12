mkdir -p build/shaders

rm -f shaders/frag.spv shaders/vert.spv
glslc shaders/frag.frag -o shaders/frag.spv
echo "frag.spv +++"
glslc shaders/vert.vert -o shaders/vert.spv
echo "vert.spv +++"

rm -f  build/shaders/frag.spv build/shaders/vert.spv
glslc shaders/frag.frag -o build/shaders/frag.spv
echo "build/frag.spv +++"
glslc shaders/vert.vert -o build/shaders/vert.spv
echo "build/vert.spv +++"
