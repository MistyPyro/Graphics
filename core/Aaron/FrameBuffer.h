#pragma once
#include "../ew/external/glad.h"
#include <iostream>

class Framebuffer
{
public:
	Framebuffer(unsigned int width, unsigned int height);
	~Framebuffer();

	void Bind();
	void UnBind();
	void BindColorTexture(unsigned int slot = 0);
	void Resize(unsigned int width, unsigned int height);

	unsigned int GetColorTexture() const { return colorTexture; }
	unsigned int GetDepthTexture() const { return depthTexture; }
	bool IsComplete() const;

private:
	unsigned int fbo;
	unsigned int colorTexture;
	unsigned int depthTexture;
	unsigned int width, height;

	void CreateTextures();
	void DeleteTextures();
};