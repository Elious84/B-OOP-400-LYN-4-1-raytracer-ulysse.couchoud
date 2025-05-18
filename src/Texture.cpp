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
            std::cerr << "Erreur: Impossible d'ouvrir le fichier texture " << filepath << std::endl;
            return;
        }

        std::string magic_number;
        ifs >> magic_number;
        if (magic_number != "P3") {
            std::cerr << "Erreur: Format de texture non supporté (PPM P3 attendu) pour " << filepath << std::endl;
            return;
        }

        int max_val;
        ifs >> this->_width >> this->_height >> max_val;
        if (this->_width <= 0 || this->_height <= 0) {
             std::cerr << "Erreur: Dimensions de texture invalides pour " << filepath << std::endl;
            return;
        }
        this->_pixels.resize(_width * _height);
        for (int i = 0; i < _width * _height; ++i) {
            int r, g, b;
            ifs >> r >> g >> b;
            _pixels[i] = math::Vector3D(
                static_cast<double>(r) / max_val, // Normaliser les couleurs en [0,1]
                static_cast<double>(g) / max_val,
                static_cast<double>(b) / max_val
            );
        }
        // std::cout << "Texture chargée: " << filepath << " (" << _width << "x" << _height << ")" << std::endl;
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
