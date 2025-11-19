/*#pragma once
#include "Shader.h"
#include "Mesh.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <vector>

namespace myLib {
	class Model
	{
	public:
		std::vector<someTexture> textures_loaded;
		Model(char* path)
		{
			loadModel(path);
		}
		void Draw(Shader& shader);
	private:
		//model data
		std::vector<Mesh> meshes;
		std::string directory = "/Spiderman-Textures";

		void loadModel(std::string path);
		void processNode(aiNode* node, const aiScene* scene);
		Mesh processMesh(aiMesh* mesh, const aiScene* scene);
		std::vector<someTexture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);
	};
}*/

#pragma once
#include "Shader.h"
#include "Mesh.h"
#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>
#include <vector>

namespace myLib {
	class Model
	{
	public:
		std::vector<someTexture> textures_loaded;
		Model(const char* path) 
		{
			loadModel(path);
		}
		void Draw(Shader& shader);
	private:
		//model data
		std::vector<Mesh> meshes;
		std::string directory;
		void loadModel(std::string path);
		void processNode(aiNode* node, const aiScene* scene);
		Mesh processMesh(aiMesh* mesh, const aiScene* scene);
		std::vector<someTexture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);
	};
}
