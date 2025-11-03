#pragma once
#include<vector>
#include<string>
#include<iostream>
#include"Mesh.h"
#include<assimp/Importer.hpp>
#include<assimp/scene.h>
#include<assimp/postprocess.h>
#include"shader.h"
#include"stb_image.h"

struct Texture {
	unsigned int id;
	std::string type;
	std::string path;
};

class Model
{
public:
	Model(std::string path);
	std::vector<Mesh> meshes;
	std::string directory;
	void Draw(Shader* shader);
	std::vector<Texture> textures;

	std::vector<Texture> loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName);
	// 从文件加载纹理（静态，无需访问类非静态成员，只需directory参数）
	static unsigned int TextureFromFile(const char* path, const std::string& directory, bool gamma = false);

private:
	void loadModel(std::string path);
	void processNode(aiNode* node, const aiScene* scene);
	Mesh processMesh(aiMesh* mesh, const aiScene* scene);
};

