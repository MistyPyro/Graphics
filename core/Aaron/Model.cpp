#include "Model.h"
#include "Vertex.h"
#include <iostream>
#include "../ew/external/stb_image.h"
#include "../ew/external/glad.h"



namespace myLib {
   // unsigned int TextureFromFile(const char* path, const std::string& directory, bool gamma = false);

    unsigned int TextureFromFile(const char* path, const std::string& directory, bool gamma = false)
    {
        std::string filename = std::string(path);

        // Extract just the filename without any directory structure
        size_t lastSlash = filename.find_last_of("/\\");
        if (lastSlash != std::string::npos) {
            filename = filename.substr(lastSlash + 1);
        }

        // Try multiple possible locations
        std::vector<std::string> possiblePaths = {
            directory + "/" + filename,
            directory + "/Spiderman-Textures/" + filename,
            "assets/models/Spiderman-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_Spiderman-Textures/" + filename,
            directory + "/Jeff-Textures/" + filename,
            "assets/models/Jeff-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_Jeff-Textures/" + filename,
            directory + "/Robot-Textures/" + filename,
            "assets/models/Robot-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_Robot-Textures/" + filename,
            directory + "/Moon-Textures/" + filename,
            "assets/models/Moon-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_Moon-Textures/" + filename,
            directory + "/BlackSpiderMan-Textures/" + filename,
            "assets/models/BlackSpiderMan-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_BlackSpiderMan-Textures/" + filename,
            directory + "/IronSpider-Textures/" + filename,
            "assets/models/IronSpider-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_IronSpider-Textures/" + filename,
            directory + "/ManSpider-Textures/" + filename,
            "assets/models/ManSpider-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_ManSpider-Textures/" + filename,
            directory + "/SpiderMech-Textures/" + filename,
            "assets/models/SpiderMech-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_SpiderMech-Textures/" + filename,
            directory + "/SpokyJeff-Textures/" + filename,
            "assets/models/SpokyJeff-Textures/" + filename,
            "/mnt/user-data/uploads/1763524792427_SpokyJeff-Textures/" + filename,


        };
        unsigned int textureID;
        glGenTextures(1, &textureID);

        int width, height, nrComponents;
        unsigned char* data = nullptr;
        std::string workingPath;

        // Try each possible path
        for (const auto& testPath : possiblePaths) {
            data = stbi_load(testPath.c_str(), &width, &height, &nrComponents, 0);
            if (data) {
                workingPath = testPath;
                std::cout << "Successfully loaded texture from: " << testPath << std::endl;
                break;
            }
        }

        if (data)
        {
            GLenum format;
            if (nrComponents == 1)
                format = GL_RED;
            else if (nrComponents == 3)
                format = GL_RGB;
            else if (nrComponents == 4)
                format = GL_RGBA;

            glBindTexture(GL_TEXTURE_2D, textureID);
            glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        }
        else
        {
            std::cout << "Texture failed to load. Tried paths:" << std::endl;
            for (const auto& testPath : possiblePaths) {
                std::cout << "  - " << testPath << std::endl;
            }
        }

        return textureID;
    }

    void Model::Draw(Shader& shader)
    {
        for (unsigned int i = 0; i < meshes.size(); i++)
            meshes[i].drawModel(shader);
    }

    void Model::loadModel(std::string path)
    {
        Assimp::Importer import;
        const aiScene* scene = import.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_GenNormals);

        if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
        {
            std::cout << "ERROR::ASSIMP::" << import.GetErrorString() << std::endl;
            return;
        }
        directory = path.substr(0, path.find_last_of('/'));

        processNode(scene->mRootNode, scene);
    }

    void Model::processNode(aiNode* node, const aiScene* scene)
    {
        // process all the node's meshes (if any)
        for (unsigned int i = 0; i < node->mNumMeshes; i++)
        {
            aiMesh* mesh = scene->mMeshes[node->mMeshes[i]];
            meshes.push_back(processMesh(mesh, scene));
        }
        // then do the same for each of its children
        for (unsigned int i = 0; i < node->mNumChildren; i++)
        {
            processNode(node->mChildren[i], scene);
        }
    }


    Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene)
    {
        myLib::MeshData meshData;

        for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            myLib::Vertex vertex;
            glm::vec3 vector;
            // process vertex positions, normals and texture coordinates
            vector.x = mesh->mVertices[i].x;
            vector.y = mesh->mVertices[i].y;
            vector.z = mesh->mVertices[i].z;
            vertex.pos = vector;
            //normals
            if (mesh->HasNormals())
            {
                vector.x = mesh->mNormals[i].x;
                vector.y = mesh->mNormals[i].y;
                vector.z = mesh->mNormals[i].z;
                vertex.normal = vector;
            }
            // texture coordinates (UVs)
            if (mesh->mTextureCoords[0]) // does the mesh contain texture coordinates?
            {
                glm::vec2 vec;
                vec.x = mesh->mTextureCoords[0][i].x;
                vec.y = mesh->mTextureCoords[0][i].y;
                vertex.uv = vec;
            }
            else
                vertex.uv = glm::vec2(0.0f, 0.0f);

            meshData.vertices.push_back(vertex);
        }

        // now walk through each of the mesh's faces
        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            aiFace face = mesh->mFaces[i];
            // retrieve all indices of the face and store them in the indices vector
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                meshData.indices.push_back(face.mIndices[j]);
        }

        // process materials - ONLY DECLARE ONCE
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];

        // DEBUG: Print material information
        std::cout << "\n=== Material Debug Info ===" << std::endl;
        std::cout << "Material Index: " << mesh->mMaterialIndex << std::endl;

        // Check all possible texture types
        aiTextureType types[] = {
            aiTextureType_DIFFUSE,
            aiTextureType_SPECULAR,
            aiTextureType_AMBIENT,
            aiTextureType_EMISSIVE,
            aiTextureType_HEIGHT,
            aiTextureType_NORMALS,
            aiTextureType_SHININESS,
            aiTextureType_OPACITY,
            aiTextureType_DISPLACEMENT,
            aiTextureType_LIGHTMAP,
            aiTextureType_REFLECTION,
            aiTextureType_BASE_COLOR,
            aiTextureType_NORMAL_CAMERA,
            aiTextureType_EMISSION_COLOR,
            aiTextureType_METALNESS,
            aiTextureType_DIFFUSE_ROUGHNESS,
            aiTextureType_AMBIENT_OCCLUSION,
            aiTextureType_UNKNOWN
        };

        const char* typeNames[] = {
            "DIFFUSE", "SPECULAR", "AMBIENT", "EMISSIVE", "HEIGHT", "NORMALS",
            "SHININESS", "OPACITY", "DISPLACEMENT", "LIGHTMAP", "REFLECTION",
            "BASE_COLOR", "NORMAL_CAMERA", "EMISSION_COLOR", "METALNESS",
            "DIFFUSE_ROUGHNESS", "AMBIENT_OCCLUSION", "UNKNOWN"
        };

        for (int i = 0; i < 18; i++) {
            unsigned int count = material->GetTextureCount(types[i]);
            if (count > 0) {
                std::cout << typeNames[i] << ": " << count << " textures" << std::endl;
                for (unsigned int j = 0; j < count; j++) {
                    aiString path;
                    material->GetTexture(types[i], j, &path);
                    std::cout << "  - " << path.C_Str() << std::endl;
                }
            }
        }

        // Check for color properties
        aiColor3D color;
        if (material->Get(AI_MATKEY_COLOR_DIFFUSE, color) == AI_SUCCESS) {
            std::cout << "Diffuse Color: (" << color.r << ", " << color.g << ", " << color.b << ")" << std::endl;
        }
        if (material->Get(AI_MATKEY_COLOR_SPECULAR, color) == AI_SUCCESS) {
            std::cout << "Specular Color: (" << color.r << ", " << color.g << ", " << color.b << ")" << std::endl;
        }
        std::cout << "========================\n" << std::endl;

        // Load textures
        // 1. diffuse maps
        std::vector<someTexture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
        meshData.textures.insert(meshData.textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        // 2. specular maps
        std::vector<someTexture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        meshData.textures.insert(meshData.textures.end(), specularMaps.begin(), specularMaps.end());
        // 3. normal maps
        std::vector<someTexture> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
        meshData.textures.insert(meshData.textures.end(), normalMaps.begin(), normalMaps.end());
        // 4. height maps
        std::vector<someTexture> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT, "texture_height");
        meshData.textures.insert(meshData.textures.end(), heightMaps.begin(), heightMaps.end());

        // return a mesh object created from the extracted mesh data
        return Mesh(meshData);
    }
    /*Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene)
    {
        myLib::MeshData meshData;



        /*std::vector<Vertex> vertices;
        std::vector<unsigned int> indices;
        std::vector<someTexture> textures;*/

      /*  for (unsigned int i = 0; i < mesh->mNumVertices; i++)
        {
            myLib::Vertex vertex;
            glm::vec3 vector;
            // process vertex positions, normals and texture coordinates
            vector.x = mesh->mVertices[i].x;
            vector.y = mesh->mVertices[i].y;
            vector.z = mesh->mVertices[i].z;
            vertex.pos = vector;
            //normals
            if (mesh->HasNormals())
            {
                vector.x = mesh->mNormals[i].x;
                vector.y = mesh->mNormals[i].y;
                vector.z = mesh->mNormals[i].z;
                vertex.normal = vector;
            }
            // texture coordinates (UVs)
            if (mesh->mTextureCoords[0]) // does the mesh contain texture coordinates?
            {
                glm::vec2 vec;
                // a vertex can contain up to 8 different texture coordinates. We thus make the assumption that we won't 
                // use models where a vertex can have multiple texture coordinates so we always take the first set (0).
                vec.x = mesh->mTextureCoords[0][i].x;
                vec.y = mesh->mTextureCoords[0][i].y;
                vertex.uv = vec;
            }
            else
                vertex.uv = glm::vec2(0.0f, 0.0f);

            meshData.vertices.push_back(vertex);
        }

        // now wak through each of the mesh's faces (a face is a mesh its triangle) and retrieve the corresponding vertex indices.
        for (unsigned int i = 0; i < mesh->mNumFaces; i++)
        {
            aiFace face = mesh->mFaces[i];
            // retrieve all indices of the face and store them in the indices vector
            for (unsigned int j = 0; j < face.mNumIndices; j++)
                meshData.indices.push_back(face.mIndices[j]);
        }
        // process materials
        aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
        // we assume a convention for sampler names in the shaders. Each diffuse texture should be named
        // as 'texture_diffuseN' where N is a sequential number ranging from 1 to MAX_SAMPLER_NUMBER. 
        // Same applies to other texture as the following list summarizes:
        // diffuse: texture_diffuseN
        // specular: texture_specularN
        // normal: texture_normalN

        // 1. diffuse maps
        std::vector<someTexture> diffuseMaps = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
        meshData.textures.insert(meshData.textures.end(), diffuseMaps.begin(), diffuseMaps.end());
        // 2. specular maps
        std::vector<someTexture> specularMaps = loadMaterialTextures(material, aiTextureType_SPECULAR, "texture_specular");
        meshData.textures.insert(meshData.textures.end(), specularMaps.begin(), specularMaps.end());
        // 3. normal maps
        std::vector<someTexture> normalMaps = loadMaterialTextures(material, aiTextureType_HEIGHT, "texture_normal");
        meshData.textures.insert(meshData.textures.end(), normalMaps.begin(), normalMaps.end());
        // 4. height maps
        std::vector<someTexture> heightMaps = loadMaterialTextures(material, aiTextureType_AMBIENT, "texture_height");
        meshData.textures.insert(meshData.textures.end(), heightMaps.begin(), heightMaps.end());



        // return a mesh object created from the extracted mesh data
        return Mesh(meshData);
    }*/

    std::vector<someTexture> Model::loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName)
    {
        std::vector<someTexture> textures;
        std::cout << "In loadMaterialTextures rn" << std::endl;
        std::cout << "In loadMaterialTextures - Type: " << typeName << ", Count: " << mat->GetTextureCount(type) << std::endl;
        for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
        {
            aiString str;
            mat->GetTexture(type, i, &str);
            bool skip = false;
            for (unsigned int j = 0; j < textures_loaded.size(); j++)
            {
                if (std::strcmp(textures_loaded[j].path.data(), str.C_Str()) == 0)
                {
                    textures.push_back(textures_loaded[j]);
                    skip = true;
                    break;
                }
            }
            if (!skip)
            {   // if texture hasn't been loaded already, load it
                someTexture texture;
                texture.id = TextureFromFile(str.C_Str(), directory);
                texture.type = typeName;
                texture.path = str.C_Str();
                textures.push_back(texture);
                textures_loaded.push_back(texture); // add to loaded textures
            }
        }
        return textures;
    }

    /*unsigned int TextureFromFile(const char* path, const std::string& directory, bool gamma)
    {
        std::string filename = std::string(path);
        filename = directory + '/' + filename;

        std::cout << "filename: " << filename << std::endl;

        unsigned int textureID;
        glGenTextures(1, &textureID);

        int width, height, nrComponents;
        unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
        if (data)
        {
            GLenum format;
            if (nrComponents == 1)
                format = GL_RED;
            else if (nrComponents == 3)
                format = GL_RGB;
            else if (nrComponents == 4)
                format = GL_RGBA;

            glBindTexture(GL_TEXTURE_2D, textureID);
            glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

            stbi_image_free(data);
        }
        else
        {
            std::cout << "Texture failed to load at path: " << path << std::endl;
            stbi_image_free(data);
        }

        return textureID;
    }*/
}
