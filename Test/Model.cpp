#include "Model.h"

Model::Model(std::string path)
{
	loadModel(path);
}

void Model::Draw(Shader* shader, const glm::mat4& modelMat)
{
	for (unsigned int i = 0; i < meshes.size(); i++)
	{
		meshes[i].Draw(shader);
	}
}

void Model::loadModel(std::string path)
{
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_FlipUVs | aiProcess_CalcTangentSpace);

	// Error checking
	if (!scene || scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE || !scene->mRootNode)
	{
		std::cout << "Assimp Error: " << importer.GetErrorString() << std::endl;
		return;

	}
	directory = path.substr(0, path.find_last_of('\\'));
	std::cout << "[Model] Model loaded: " << path << std::endl;
	std::cout << "[Model] Directory: " << directory << std::endl;
	std::cout << "[Model] Mesh count: " << scene->mNumMeshes << std::endl;
	processNode(scene->mRootNode, scene);
}

void Model::processNode(aiNode* node, const aiScene* scene)
{
	//std::cout << node->mName.data << std::endl;
	for (unsigned int i = 0; i < node->mNumMeshes; i++)
	{
		aiMesh* importMesh = scene->mMeshes[node->mMeshes[i]];
		meshes.push_back(processMesh(importMesh, scene));

	}
	for (unsigned int i = 0; i < node->mNumChildren; i++)
	{
		processNode(node->mChildren[i], scene);
	}
}

Mesh Model::processMesh(aiMesh* mesh, const aiScene* scene)
{
	std::vector<Vertex> Vertices;
	std::vector<unsigned int> Indices;
	std::vector<Texture> Textures;

	for (unsigned int i = 0; i < mesh->mNumVertices; i++)
	{
		Vertex tempVert;

		glm::vec3 tempVec;
		//position
		tempVec.x = mesh->mVertices[i].x;
		tempVec.y = mesh->mVertices[i].y;
		tempVec.z = mesh->mVertices[i].z;
		tempVert.Position = tempVec;
		//normal
		tempVec.x = mesh->mNormals[i].x;
		tempVec.y = mesh->mNormals[i].y;
		tempVec.z = mesh->mNormals[i].z;
		tempVert.Normal = tempVec;
		// Check if mesh has texture coordinates
		if (mesh->mTextureCoords[0])
		{
			glm::vec2 texvec;
			texvec.x = mesh->mTextureCoords[0][i].x;
			texvec.y = mesh->mTextureCoords[0][i].y;
			tempVert.TexCoords = texvec;
		}
		else
			tempVert.TexCoords = glm::vec2(0.0f, 0.0f);

		Vertices.push_back(tempVert);
	}

	for (unsigned int i = 0; i < mesh->mNumFaces; i++)
	{
		aiFace face = mesh->mFaces[i];
		for (unsigned int j = 0; j < face.mNumIndices; j++)
		{
			Indices.push_back(face.mIndices[j]);
		}
	}
	// Process materials
	if (mesh->mMaterialIndex >= 0)
	{
		aiMaterial* material = scene->mMaterials[mesh->mMaterialIndex];
		// Diffuse map
		std::vector<Texture> diffuseMap = loadMaterialTextures(material, aiTextureType_DIFFUSE, "texture_diffuse");
		Textures.insert(Textures.end(), diffuseMap.begin(), diffuseMap.end());
	}


	return Mesh(Vertices, Indices, Textures);

}
std::vector<Texture> Model::loadMaterialTextures(aiMaterial* mat, aiTextureType type, std::string typeName)
{
	std::vector<Texture> textures;
	for (unsigned int i = 0; i < mat->GetTextureCount(type); i++)
	{
		aiString str;
		mat->GetTexture(type, i, &str);
		bool skip = false;

		for (unsigned int j = 0; j < this->textures.size(); j++)
		{
			if (std::strcmp(this->textures[j].path.data(), str.C_Str()) == 0)
			{
				textures.push_back(this->textures[j]);
				skip = true;
				break;
			}
		}
		if (!skip)
		{
			Texture texture;
			texture.id = Model::TextureFromFile(str.C_Str(), this->directory);
			texture.type = typeName;
			texture.path = str.C_Str();
			textures.push_back(texture);
			this->textures.push_back(texture);
		}
	}
	return textures;
}
unsigned int Model::TextureFromFile(const char* path, const std::string& directory, bool gamma)
{
	std::string filename = std::string(path);
	// Check if path is absolute (contains : or starts with /)
	if (filename.find(':') != std::string::npos || filename[0] == '/' || filename[0] == '\\') {
		// Path is absolute, use as is
		// But replace forward slashes with backslashes for Windows
		for (size_t i = 0; i < filename.length(); i++) {
			if (filename[i] == '/') filename[i] = '\\';
		}
	}
	else {
		// Path is relative, concatenate with directory
		filename = directory + '\\' + filename;
	}

	unsigned int textureID;
	glGenTextures(1, &textureID);

	int width, height, nrComponents;
	unsigned char* data = stbi_load(filename.c_str(), &width, &height, &nrComponents, 0);
	if (data)
	{
		// Check if texture is too large (warn but use default texture instead)
		const int MAX_TEXTURE_SIZE = 2048;
		if (width > MAX_TEXTURE_SIZE || height > MAX_TEXTURE_SIZE) {
			std::cout << "[Texture] WARNING: Texture too large (" << width << "x" << height << "), using default white texture" << std::endl;
			stbi_image_free(data);

			// Create a simple white texture instead
			unsigned char whitePixel[] = { 255, 255, 255, 255 };
			glBindTexture(GL_TEXTURE_2D, textureID);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

			return textureID;
		}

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

		std::cout << "[Texture] Loaded: " << filename << " (" << width << "x" << height << ", " << nrComponents << " channels)" << std::endl;
		stbi_image_free(data);
	}
	else
	{
		std::cout << "[Texture] Failed to load: " << filename << std::endl;
		std::cout << "[Texture] Creating default white texture instead" << std::endl;

		// Create a 1x1 white texture as fallback
		unsigned char whitePixel[] = { 255, 255, 255, 255 };
		glBindTexture(GL_TEXTURE_2D, textureID);
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, whitePixel);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		stbi_image_free(data);
	}

	return textureID;
}