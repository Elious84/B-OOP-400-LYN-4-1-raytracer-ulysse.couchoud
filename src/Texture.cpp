/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Texture
*/

#include "../include/Texture.hpp"
#include <fstream>

Texture::Texture()
{
    this->_width = 0;
    this->_height = 0;
}

Texture::~Texture()
{
}

Texture::Texture(const std::string filepath)
{
    std::ifstream ifs(filepath);
    if (!ifs) {
            throw Texture::Error("Erreur: Impossible d'ouvrir le fichier texture");
        }

        std::string magic_number;
        ifs >> magic_number;
        if (magic_number != "P3") {
            throw Texture::Error("Erreur: Format de texture non supporté (PPM P3 attendu)");
        }

        int max_val;
        ifs >> this->_width >> this->_height >> max_val;
        if (this->_width <= 0 || this->_height <= 0) {
            throw Texture::Error("Erreur: Dimensions de texture invalides.");
        }
        this->_pixels.resize(_width * _height);
        for (int i = 0; i < _width * _height; ++i) {
            int r, g, b;
            ifs >> r >> g >> b;
            _pixels[i] = math::Vector3D(
                static_cast<double>(r) / max_val,
                static_cast<double>(g) / max_val,
                static_cast<double>(b) / max_val
            );
        }
}

int Texture::getWidth() const
{
    return this->_width;
}


int Texture::getHeight() const
{
    return this->_height;
}

const std::vector<math::Vector3D> Texture::getPixels() const
{
    return this->_pixels;
}

Texture::Error::Error(std::string errorMsg) : _errorMsg(errorMsg) 
{
}

const char *Texture::Error::what() const noexcept {
    return _errorMsg.c_str();
}
