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

        class Error : public std::exception {
            public:
                Error(std::string errorMsg);
                ~Error() noexcept = default;
                void setError(std::string errorMsg);
                virtual const char *what() const noexcept override;
            private:
                std::string _errorMsg;
        };

    protected:
    private:
        int _width = 0;
        int _height = 0;
        std::vector<math::Vector3D> _pixels;
};
