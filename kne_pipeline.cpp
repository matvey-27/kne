#include "kne_pipeline.hpp"

#include <fstream>
#include <stdexcept>

#ifdef DEBUG
#include<iostream>
#endif

namespace kne {
    KnePipeline::KnePipeline(const std::string& vertFilepath, const std::string& fragFilepath){
        createGraphicsPipeline(vertFilepath, fragFilepath);
    }

   std::vector<char> KnePipeline::readFile(const std::string& filepath){
        std::ifstream file(filepath, std::ios::ate | std::ios::binary);

        if (!file.is_open()){
            throw std::runtime_error("failed to open file: " + filepath);
        }

        size_t fileSize = static_cast<size_t>(file.tellg());
        std::vector<char> buffer(fileSize);
        
        file.seekg(0);
        file.read(buffer.data(), fileSize);

        file.close();

        return buffer;
    }

void KnePipeline::createGraphicsPipeline(
    const std::string& vertFilepath, const std::string& fragFilepath){
    auto vertCode = readFile(vertFilepath);
    auto fragCode = readFile(fragFilepath);

    #ifdef DEBUG
    std::cout << "size vert code: " << vertCode.size() << "\n";
    std::cout << "size frag code: " << fragCode.size() << "\n";
    #endif
}

}
