/*
** EPITECH PROJECT, 2025
** Untitled (Workspace)
** File description:
** Texture
*/

#pragma once
#include "Vector3D.hpp"
#include "Include.hpp"

class Texture {
    public:
        Texture();
        Texture(const std::string filepath);
        ~Texture();
        int getWidth() const;
        int getHeight() const;
        const std::vector<math::Vector3D> getPixels() const;

    protected:
    private:
        int _width = 0;
        int _height = 0;
        std::vector<math::Vector3D> _pixels;
};
