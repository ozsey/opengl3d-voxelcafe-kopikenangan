#include <GL/glut.h>
#include <SOIL.h>
#include <cmath>
#include <map>
#include <string>

// Ukuran dunia
const int worldSize = 70;

// Posisi kamera
float cameraX = 10, cameraY = 5, cameraZ = 10;
float cameraAngleX = 0, cameraAngleY = 0;

// ID tekstur
std::map<std::string, GLuint> textures;

void loadTexture(const std::string& name, const std::string& path) {
    GLuint texture = SOIL_load_OGL_texture(
        path.c_str(),
        SOIL_LOAD_AUTO,
        SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y | SOIL_FLAG_TEXTURE_REPEATS
    );

    if (!texture) {
        printf("SOIL loading error: '%s'\n", SOIL_last_result());
        return;
    }

    textures[name] = texture;
    glBindTexture(GL_TEXTURE_2D, texture);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
}

void loadTextures() {
    const std::string colorBasePath = "C:/Users/lenov/Desktop/Temp/TR_DOSEN/texture/color/";
    const std::string textureBasePath = "C:/Users/lenov/Desktop/Temp/TR_DOSEN/texture/";

    loadTexture("red", colorBasePath + "red.jpg");
    loadTexture("black", colorBasePath + "black.jpg");
    loadTexture("white", colorBasePath + "white.jpg");
    loadTexture("darkgold", colorBasePath + "darkgold.jpg");

    loadTexture("grass", textureBasePath + "grass.jpg");
    loadTexture("oakwood", textureBasePath + "oakwood.jpg");
    loadTexture("ceramic", textureBasePath + "ceramic.jpg");
    loadTexture("ceramic2", textureBasePath + "ceramic2.jpg");
    loadTexture("baristabar", textureBasePath + "baristabar.jpg");
    loadTexture("whitetexture", textureBasePath + "whitetexture.jpg");
    loadTexture("blacktexture", textureBasePath + "blacktexture.jpg");
    loadTexture("glass", textureBasePath + "glass.jpg");
    loadTexture("tv1", textureBasePath + "tv1.jpg");
    loadTexture("tv2", textureBasePath + "tv2.jpg");
    loadTexture("order", textureBasePath + "order.jpg");
    loadTexture("pickup", textureBasePath + "pickup.jpg");
    loadTexture("whitesquare", textureBasePath + "whitesquare.jpg");
    loadTexture("ceiling", textureBasePath + "ceiling.jpg");
    loadTexture("irondoor", textureBasePath + "irondoor.jpg");
    loadTexture("banner1", textureBasePath + "banner1.jpg");
    loadTexture("banner2", textureBasePath + "banner2.jpg");
    loadTexture("banner3", textureBasePath + "banner3.jpg");
    loadTexture("oakplanks", textureBasePath + "oakplanks.jpg");
    loadTexture("netherite", textureBasePath + "netherite.jpg");
    loadTexture("darkoak", textureBasePath + "darkoak.jpg");
    loadTexture("ac", textureBasePath + "ac.jpg");
    loadTexture("box", textureBasePath + "box.jpg");
    loadTexture("promo1", textureBasePath + "promo1.jpg");
    loadTexture("promo2", textureBasePath + "promo2.jpg");
    loadTexture("promo3", textureBasePath + "promo3.jpg");
    loadTexture("promo4", textureBasePath + "promo4.jpg");
    loadTexture("promo5", textureBasePath + "promo5.jpg");
    loadTexture("stuff1", textureBasePath + "stuff1.jpg");
    loadTexture("stuff2", textureBasePath + "stuff2.jpg");
    loadTexture("stuff3", textureBasePath + "stuff3.jpg");
    loadTexture("stuff4", textureBasePath + "stuff4.jpg");
    loadTexture("stuff5", textureBasePath + "stuff5.jpg");
    loadTexture("stuff6", textureBasePath + "stuff6.jpg");
    loadTexture("stuff7", textureBasePath + "stuff7.jpg");
    loadTexture("stuff8", textureBasePath + "stuff8.jpg");
    loadTexture("night", textureBasePath + "night.jpg");
    loadTexture("nightmoon", textureBasePath + "nightmoon.jpg");
    loadTexture("chest", textureBasePath + "chest.jpg");
}

void drawGround(float x, float y, float z) {
    glBindTexture(GL_TEXTURE_2D, textures["grass"]);
    glBegin(GL_QUADS);

    // Top
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y + 1, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + 1, y + 1, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + 1, y + 1, z + 1);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + 1, z + 1);

    // Bottom
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + 1, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + 1, y, z + 1);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y, z + 1);

    // Front
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z + 1);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + 1, y, z + 1);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + 1, y + 1, z + 1);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + 1, z + 1);

    // Back
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + 1, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + 1, y + 1, z);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + 1, z);

    // Left
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x, y, z + 1);
    glTexCoord2f(1.0, 1.0); glVertex3f(x, y + 1, z + 1);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + 1, z);

    // Right
    glTexCoord2f(0.0, 0.0); glVertex3f(x + 1, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + 1, y, z + 1);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + 1, y + 1, z + 1);
    glTexCoord2f(0.0, 1.0); glVertex3f(x + 1, y + 1, z);

    glEnd();
}

void drawBlock(float x, float y, float z, float sizeX, float sizeY, float sizeZ, const std::string& textureName) {
    glBindTexture(GL_TEXTURE_2D, textures[textureName]);
    glBegin(GL_QUADS);

    // Atas
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y + sizeY, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + sizeX, y + sizeY, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + sizeX, y + sizeY, z + sizeZ);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + sizeY, z + sizeZ);

    // Bawah
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + sizeX, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + sizeX, y, z + sizeZ);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y, z + sizeZ);

    // Depan
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z + sizeZ);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + sizeX, y, z + sizeZ);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + sizeX, y + sizeY, z + sizeZ);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + sizeY, z + sizeZ);

    // Belakang
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + sizeX, y, z);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + sizeX, y + sizeY, z);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + sizeY, z);

    // Kiri
    glTexCoord2f(0.0, 0.0); glVertex3f(x, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x, y, z + sizeZ);
    glTexCoord2f(1.0, 1.0); glVertex3f(x, y + sizeY, z + sizeZ);
    glTexCoord2f(0.0, 1.0); glVertex3f(x, y + sizeY, z);

    // Kanan
    glTexCoord2f(0.0, 0.0); glVertex3f(x + sizeX, y, z);
    glTexCoord2f(1.0, 0.0); glVertex3f(x + sizeX, y, z + sizeZ);
    glTexCoord2f(1.0, 1.0); glVertex3f(x + sizeX, y + sizeY, z + sizeZ);
    glTexCoord2f(0.0, 1.0); glVertex3f(x + sizeX, y + sizeY, z);

    glEnd();
}

void drawFurnitureSet1(float x, float y, float z) {
    // Meja
    drawBlock(x, y + 2.5, z, 1, 0.2, 1, "netherite");
    drawBlock(x + 0.5, y + 1.5, z + 0.5, 0.1, 1, 0.1, "netherite");

    // Kursi
    drawBlock(x, y + 2, z + 2, 1, 1, 0.1, "netherite");
    drawBlock(x, y + 2, z + 1, 1, 0.1, 1, "netherite");
    drawBlock(x + 0.3, y + 1.5, z + 1.5, 0.3, 0.5, 0.3, "netherite");

    drawBlock(x, y + 2, z - 1, 1, 1, 0.1, "netherite");
    drawBlock(x, y + 2, z - 1, 1, 0.1, 1, "netherite");
    drawBlock(x + 0.3, y + 1.5, z - 0.8, 0.3, 0.5, 0.3, "netherite");
}

void drawFurnitureSet2(float x, float y, float z) {
    // Meja
    drawBlock(x, y + 2.5, z, 1, 0.2, 1, "darkoak");
    drawBlock(x + 0.5, y + 1.5, z + 0.5, 0.1, 1, 0.1, "darkoak");

    // Kursi
    drawBlock(x, y + 2, z + 2, 1, 1, 0.1, "darkoak");
    drawBlock(x, y + 2, z + 1, 1, 0.1, 1, "darkoak");
    drawBlock(x + 0.3, y + 1.5, z + 1.5, 0.3, 0.5, 0.3, "darkoak");

    drawBlock(x, y + 2, z - 1, 1, 1, 0.1, "darkoak");
    drawBlock(x, y + 2, z - 1, 1, 0.1, 1, "darkoak");
    drawBlock(x + 0.3, y + 1.5, z - 0.8, 0.3, 0.5, 0.3, "darkoak");
}

void renderBlocks() {
    drawBlock(2, 0, 2, 1, 5, 1, "oakwood");

    // Start
    // drawBlock(35, 0, 10, 1, 1.5, 1, "red");

    // Teras (Lt. 1)
    drawBlock(35, 0, 10, 5, 1.5, 1, "ceramic2");
    drawBlock(35, 0, 10, -5, 1.5, 1, "ceramic2");
    drawBlock(35, 0, 11, 6, 1.5, 5, "ceramic2");
    drawBlock(35, 0, 11, -6, 1.5, 5, "ceramic2");
    drawBlock(35, 0, 16, 6, 2, 3, "ceramic2");
    drawBlock(35, 0, 16, -6, 2, 3, "ceramic2");

    // Lantai (Lt) 1
    drawBlock(35, 0, 19, 7, 2, 23, "ceramic");
    drawBlock(35, 0, 19, -7, 2, 23, "ceramic");

    // Dinding (Lt. 1)
    // Kiri
    // drawBlock(27, 0, 19, 1, 2, 1, "red");
    drawBlock(27, 0, 19, 1, 5, 23, "blacktexture");
    drawBlock(28, 2, 25, 1, 3, 1, "blacktexture");
    drawBlock(28, 5, 25, 1, 3, 1, "whitetexture");
    drawBlock(28, 2, 30, 1, 3, 1, "blacktexture");
    drawBlock(28, 5, 30, 1, 3, 1, "whitetexture");
    drawBlock(28, 2, 35, 1, 3, 1, "blacktexture");
    drawBlock(28, 5, 35, 1, 3, 1, "whitetexture");
    drawBlock(28, 2, 40, 1, 3, 1, "blacktexture");
    drawBlock(28, 5, 40, 1, 3, 1, "whitetexture");
    // drawBlock(27, 5, 19, 1, 1, 1, "red");
    drawBlock(27, 5, 19, 1, 4, 23, "whitetexture");
    // Belakang
    // drawBlock(27, 0, 42, 1, 2, 1, "red");
    drawBlock(27, 0, 42, 16, 5, 1, "blacktexture");
    // drawBlock(27, 5, 42, 1, 1, 1, "red");
    drawBlock(27, 5, 42, 16, 4, 1, "whitetexture");
    // Kanan
    // drawBlock(42, 0, 19, 1, 2, 1, "red");
    drawBlock(42, 0, 19, 1, 9, 23, "whitetexture");
    drawBlock(26, 1, 19, 1, 5, 25, "whitetexture");
    drawBlock(27, 1, 43, 16, 5, 1, "whitetexture");

    // Baristabar
    drawBlock(37, 2, 20, 1, 0.25, 6, "darkgold");
    drawBlock(37, 2.25, 20, 1, 1, 1, "baristabar");
    drawBlock(37, 3.5, 21, 0.05, 0.25, 1, "order");
    drawBlock(37, 2.25, 21, 1, 1, 1, "baristabar");
    drawBlock(37, 2.25, 22, 1, 1, 1, "baristabar");
    drawBlock(37, 3.5, 23, 0.05, 0.25, 3, "pickup");
    drawBlock(37, 2.25, 23, 1, 1, 1, "baristabar");
    drawBlock(37, 2.25, 24, 1, 1, 1, "baristabar");
    drawBlock(37, 2.25, 25, 1, 1, 1, "baristabar");
    drawBlock(37, 3.26, 20, 1, 0.25, 6, "darkgold");

    // Ruang Barista
    drawBlock(37, 2, 26, 1, 2, 3, "blacktexture");
    drawBlock(37, 4, 26, 1, 4, 3, "whitetexture");
    drawBlock(37, 2, 30, 1, 2, 1, "blacktexture");
    drawBlock(37, 4, 30, 1, 4, 1, "whitetexture");
    drawBlock(38, 2, 30, 4, 6, 1, "whitetexture");
    drawBlock(38, 2, 26, 2, 6, 1, "whitetexture");
    drawBlock(40, 5, 26, 2, 3, 1, "whitetexture");
    drawBlock(37.5, 2, 29, 0.5, 3, 1, "irondoor");
    drawBlock(37, 5, 29, 1, 3, 1, "whitetexture");
    drawBlock(40, 2, 26.5, 2, 3, 0.5, "irondoor");

    // Ruang Staff
    drawBlock(39, 2, 34, 3, 6, 1, "whitetexture");
    drawBlock(38, 2, 34, 1, 3, 1, "blacktexture");
    drawBlock(38, 5, 34, 1, 3, 1, "whitetexture");
    drawBlock(37, 2, 34, 1, 3, 7, "blacktexture");
    drawBlock(37, 5, 34, 1, 3, 7, "whitetexture");
    drawBlock(37, 5, 41, 1, 3, 1, "whitetexture");
    drawBlock(37.5, 2, 41, 0.5, 3, 1, "irondoor");

    // WC
    drawBlock(39, 5, 33, 1, 3, 1, "whitetexture");
    drawBlock(39, 5, 33, 1, 3, 1, "whitetexture");
    drawBlock(40, 5, 31, 1, 3, 2, "whitetexture");
    drawBlock(39, 2, 31, 1, 3, 2, "whitetexture");
    drawBlock(39.5, 2, 33, 0.5, 3, 1, "irondoor");

    // Pintu Masuk
    drawBlock(42, 6, 19, -14, 1, 1, "oakwood");

    drawBlock(41, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(41, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(41, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(41, 5, 19.5, 1, 1, 0.5, "glass");
    drawBlock(40, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(40, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(40, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(40, 5, 19.5, 1, 1, 0.5, "glass");

    drawBlock(39, 2, 19, 1, 5, 1, "oakwood");

    drawBlock(38, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(38, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(38, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(38, 5, 19.5, 1, 1, 0.5, "glass");
    drawBlock(37, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(37, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(37, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(37, 5, 19.5, 1, 1, 0.5, "glass");

    drawBlock(36, 2, 19, 1, 5, 1, "oakwood");

    drawBlock(35, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(35, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(35, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(35, 5, 19.5, 1, 1, 0.5, "glass");
    drawBlock(34, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(34, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(34, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(34, 5, 19.5, 1, 1, 0.5, "glass");

    drawBlock(33, 2, 19, 1, 5, 1, "oakwood");

    drawBlock(29, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(29, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(29, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(29, 5, 19.5, 1, 1, 0.5, "glass");
    drawBlock(28, 2, 19.5, 1, 1, 0.5, "glass");
    drawBlock(28, 3, 19.5, 1, 1, 0.5, "glass");
    drawBlock(28, 4, 19.5, 1, 1, 0.5, "glass");
    drawBlock(28, 5, 19.5, 1, 1, 0.5, "glass");

    drawBlock(30, 2, 19, 1, 5, 1, "oakwood");

    drawBlock(42, 7, 19, -1, 1, 1, "glass");
    drawBlock(41, 7, 19, -1, 1, 1, "glass");
    drawBlock(40, 7, 19, -1, 1, 1, "glass");
    drawBlock(39, 7, 19, -1, 1, 1, "glass");
    drawBlock(38, 7, 19, -1, 1, 1, "glass");
    drawBlock(37, 7, 19, -1, 1, 1, "glass");
    drawBlock(36, 7, 19, -1, 1, 1, "glass");
    drawBlock(35, 7, 19, -1, 1, 1, "glass");
    drawBlock(34, 7, 19, -1, 1, 1, "glass");
    drawBlock(33, 7, 19, -1, 1, 1, "glass");
    drawBlock(32, 7, 19, -1, 1, 1, "glass");
    drawBlock(31, 7, 19, -1, 1, 1, "glass");
    drawBlock(30, 7, 19, -1, 1, 1, "glass");
    drawBlock(29, 7, 19, -1, 1, 1, "glass");

    // Langit-langit (Lt. 1)
    drawBlock(42, 8, 19, -14, 1, 23, "ceiling");

    // Tangga
    drawBlock(35, 2, 31, 1, 0.5, 2, "ceramic");
    drawBlock(35.5, 2, 31, 0.5, 1, 2, "ceramic");
    drawBlock(36, 2, 31, 1, 1, 2, "whitetexture");
    drawBlock(36, 3, 31, 1, 0.5, 2, "ceramic");
    drawBlock(36.5, 3, 31, 0.5, 1, 2, "ceramic");
    drawBlock(37, 3, 31, 1, 1, 2, "whitetexture");
    drawBlock(37, 4, 31, 1, 0.5, 2, "ceramic");
    drawBlock(37.5, 4, 31, 0.5, 1, 2, "ceramic");
    drawBlock(38, 4, 31, 1, 1, 2, "whitetexture");
    drawBlock(38, 5, 31, 1, 0.5, 2, "ceramic");
    drawBlock(38.5, 5, 31, 0.5, 1, 2, "ceramic");
    drawBlock(39, 6, 31, 1, 0.25, 2, "ceramic");

    // Meja Barista 1
    drawBlock(41, 2, 20, 1, 1.5, 2, "whitesquare");
    drawBlock(41, 2, 22.5, 1, 1.5, 1.5, "whitesquare");
    drawBlock(41, 2, 24, 1, 1.5, 1, "whitesquare");

    // Dinding (Lt. 2)
    // Roof
    drawBlock(28, 17, 22, 14, 1, 20, "ceiling");
    // Kiri
    drawBlock(27, 10, 22, 1, 3, 20, "blacktexture");
    drawBlock(27, 13, 22, 1, 4, 20, "whitetexture");
    // Kanan
    drawBlock(42, 10, 22, 1, 3, 20, "whitetexture");
    drawBlock(42, 13, 22, 1, 4, 20, "whitetexture");
    // Belakang
    drawBlock(27, 10, 42, 16, 3, 1, "whitetexture");
    drawBlock(27, 13, 42, 16, 4, 1, "whitetexture");
    // Depan
    drawBlock(30, 10, 20, 1, 3, 3, "blacktexture");
    drawBlock(30, 13, 20, 1, 4, 3, "whitetexture");
    drawBlock(31, 10, 20, 8, 3, 1, "blacktexture");
    drawBlock(31, 13, 20, 8, 4, 1, "whitetexture");
    drawBlock(39, 10, 20, 1, 3, 3, "blacktexture");
    drawBlock(39, 13, 20, 1, 4, 3, "whitetexture");
    drawBlock(31, 17, 21, 8, 1, 1, "whitetexture");
    // Jendela
    drawBlock(28, 10, 22.5, 1, 1, 0.5, "glass");
    drawBlock(28, 11, 22.5, 1, 1, 0.5, "glass");
    drawBlock(28, 12, 22.5, 1, 1, 0.5, "glass");
    drawBlock(28, 13, 22.5, 1, 1, 0.5, "glass");
    drawBlock(28, 14, 22.5, 1, 1, 0.5, "glass");
    drawBlock(28, 15, 22, 2, 2, 1, "whitetexture");
    drawBlock(29, 10, 22.5, 1, 1, 0.5, "glass");
    drawBlock(29, 11, 22.5, 1, 1, 0.5, "glass");
    drawBlock(29, 12, 22.5, 1, 1, 0.5, "glass");
    drawBlock(29, 13, 22.5, 1, 1, 0.5, "glass");
    drawBlock(29, 14, 22.5, 1, 1, 0.5, "glass");

    drawBlock(40, 10, 22.5, 1, 1, 0.5, "glass");
    drawBlock(40, 11, 22.5, 1, 1, 0.5, "glass");
    drawBlock(40, 12, 22.5, 1, 1, 0.5, "glass");
    drawBlock(40, 13, 22.5, 1, 1, 0.5, "glass");
    drawBlock(40, 14, 22.5, 1, 1, 0.5, "glass");
    drawBlock(40, 15, 22, 2, 2, 1, "whitetexture");
    drawBlock(41, 10, 22.5, 1, 1, 0.5, "glass");
    drawBlock(41, 11, 22.5, 1, 1, 0.5, "glass");
    drawBlock(41, 12, 22.5, 1, 1, 0.5, "glass");
    drawBlock(41, 13, 22.5, 1, 1, 0.5, "glass");
    drawBlock(41, 14, 22.5, 1, 1, 0.5, "glass");

    // Lantai 2
    drawBlock(27, 9, 19, 16, 1, 24, "ceramic");
}

void renderInterior(){
    // TV
    drawBlock(39.5, 6.5, 21, -0.25, 1.5, 0.1, "black");
    drawBlock(39, 6, 20, -0.1, 1, 2, "tv1");
    drawBlock(39.5, 6.5, 23.5, -0.25, 1.5, 0.1, "black");
    drawBlock(39, 6, 22.2, -0.1, 1, 2, "tv2");

    //FS2
    // sisi Kiri
    drawFurnitureSet2(29, 0.5, 22);
    drawFurnitureSet2(30.1, 0.5, 22);
    drawFurnitureSet2(29, 0.5, 27);
    drawFurnitureSet2(30.1, 0.5, 27);
    drawFurnitureSet2(29, 0.5, 32);
    drawFurnitureSet2(30.1, 0.5, 32);
    drawFurnitureSet2(29, 0.5, 37);
    drawFurnitureSet2(30.1, 0.5, 37);
    // sisi Kanan
    drawFurnitureSet2(36, 0.5, 27);
    drawFurnitureSet2(36, 0.5, 35);
    drawFurnitureSet2(36, 0.5, 39);

    // AC
    drawBlock(28, 7, 21, 0.5, 0.75, 3, "ac");
    drawBlock(28, 7, 26.5, 0.5, 0.75, 3, "ac");
    drawBlock(28, 7, 31.5, 0.5, 0.75, 3, "ac");
    drawBlock(28, 7, 36.5, 0.5, 0.75, 3, "ac");

    // Inventory
    drawBlock(38, 2, 35, 2, 1, 1, "chest");drawBlock(40, 2, 35, 2, 1, 1, "chest");
    drawBlock(38, 3, 35, 2, 1, 1, "chest");drawBlock(40, 3, 35, 2, 1, 1, "chest");
    drawBlock(38, 4, 35, 2, 1, 1, "chest");drawBlock(40, 4, 35, 2, 1, 1, "chest");
    drawBlock(38, 5, 35, 2, 1, 1, "chest");drawBlock(40, 5, 35, 2, 1, 1, "chest");


    // Box
    drawBlock(29, 2, 25, 1, 2, 1, " ");

    // Promo
    drawBlock(37.2, 3.5, 20, 0.01, 1, 1, "promo1");
    drawBlock(37, 3.5, 20.2, 0.01, 0.2, 0.5, "promo2");
    drawBlock(37, 3.5, 22, 0.01, 0.5, 1, "promo3");
    drawBlock(37.1, 3.5, 22, 0.01, 1.2, 0.5, "promo4");
    drawBlock(37.1, 3.5, 22.6, 0.01, 1, 0.4, "promo5");

    // Stuff
    drawBlock(37.5, 3.5, 21, 0.05, 0.75, 1, "stuff1");
    drawBlock(37.6, 3.5, 21, 0.02, 0.5, 1, "stuff2");
    drawBlock(37.7, 3.5, 21, 0.3, 0.05, 0.7, "black");
    drawBlock(37.1, 3.5, 23.1, 0.75, 1, 1, "stuff3");
    drawBlock(37.1, 3.5, 24.2, 0.75, 0.6, 0.3, "stuff4");
    drawBlock(37.1, 3.5, 24.8, 0.75, 0.6, 0.3, "stuff4");
    drawBlock(37.1, 3.5, 25.2, 0.4, 0.8, 0.7, "stuff5");
    drawBlock(41, 3.5, 20.1, 1, 1, 1.8, "stuff6");
    drawBlock(41, 3.5, 22.6, 1, 1, 1.5, "stuff7");
    drawBlock(41, 3.5, 24.4, 0.5, 1.25, 0.4, "stuff8");
}

void renderExterior(){
    // Banner 1
    drawBlock(31, 10, 19.5, 8, 6, 0.5, "banner1");

    // Roof
    drawBlock(28, 8, 19, 14, 1, -8, "oakplanks");
    drawBlock(30, 9, 19, 1, 1, -8, "oakwood");
    drawBlock(33, 9, 19, 1, 1, -7, "oakwood");
    drawBlock(36, 9, 19, 1, 1, -7, "oakwood");
    drawBlock(39, 9, 19, 1, 1, -8, "oakwood");

    // Banner 2
    drawBlock(32, 9, 12, 6, 2, -0.5, "banner2");

    // Banner 3
    drawBlock(29, 1, 10, 0.75, 7, 0.75, "oakwood");
    drawBlock(29, 8, 10, 0.5, 3, 0.5, "oakplanks");
    drawBlock(29, 8, 10, 0.5, 3, -5, "banner3");

    // Pager Teras
    drawBlock(29, 1.5, 11, 0.3, 6.5, 0.3, "oakwood");
    drawBlock(29, 2, 18, 1, 1.1, 1, "oakwood");
    drawBlock(29, 2, 18, 0.3, 1.1, -6.7, "oakplanks");

    drawBlock(40.5, 1.5, 11, 0.3, 6.5, 0.3, "oakwood");
    drawBlock(40, 2, 18, 1, 1.1, 1, "oakwood");
    drawBlock(40.5, 2, 18, 0.3, 1.1, -6.7, "oakplanks");

    // FS1
    drawFurnitureSet1(30, 0, 13);
    drawFurnitureSet1(31.1, 0, 13);
    drawFurnitureSet1(35.9, 0, 13);
    drawFurnitureSet1(37, 0, 13);
    drawFurnitureSet1(39, 0, 13);
}

void renderBG(){
    // Belakang
    drawBlock(0, 1, (worldSize - 1), worldSize, (worldSize / 2), 1, "nightmoon");

    // Atas
    drawBlock(0, worldSize / 2, 0, worldSize, 1, worldSize, "night");

    // Kanan
    drawBlock((worldSize - 1), 1, 0, 1, (worldSize / 2), worldSize, "night");

    // Kiri
    drawBlock(0, 1, 0, 1, (worldSize / 2), worldSize, "night");

    // Depan
    drawBlock(0, 1, 0, worldSize, (worldSize / 2), 1, "night");
}

void renderWorld() {
    for (int x = 0; x < worldSize; ++x) {
        for (int z = 0; z < worldSize; ++z) {
            if (x == 0 && z == 0) {
                glColor3f(1.0, 0.0, 0.0);
            } else {
                glColor3f(0.5, 0.5, 0.5);
            }
            drawGround(x, 0, z);
        }
    }
    renderBlocks();
    renderInterior();
    renderExterior();
    renderBG();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(cameraX,
              cameraY,
              cameraZ,
              cameraX + sin(cameraAngleX),
              cameraY + tan(cameraAngleY),
              cameraZ + cos(cameraAngleX), 0, 1, 0);

    renderWorld();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45, (float)w / h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y) {
    const float speed = 0.5;
    switch (key) {
        case 'w':
            cameraX += speed * sin(cameraAngleX);
            cameraZ += speed * cos(cameraAngleX);
            break;
        case 's':
            cameraX -= speed * sin(cameraAngleX);
            cameraZ -= speed * cos(cameraAngleX);
            break;
        case 'a':
            cameraX += speed * cos(cameraAngleX);
            cameraZ -= speed * sin(cameraAngleX);
            break;
        case 'd':
            cameraX -= speed * cos(cameraAngleX);
            cameraZ += speed * sin(cameraAngleX);
            break;
        case 'q':
            cameraY += speed;
            break;
        case 'e':
            cameraY -= speed;
            break;
    }
    glutPostRedisplay();
}

void mouse(int x, int y) {
    static bool warp = false;
    if (!warp) {
        int dx = x - 400;
        int dy = y - 300;

        cameraAngleX -= dx * 0.001;
        cameraAngleY -= dy * 0.001;

        if (cameraAngleY > 1.5) cameraAngleY = 1.5;
        if (cameraAngleY < -1.5) cameraAngleY = -1.5;

        warp = true;
        glutWarpPointer(400, 300);
    } else {
        warp = false;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Tugas Rancang (GRAFKOM)");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_TEXTURE_2D);

    loadTextures();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutPassiveMotionFunc(mouse);

    glutWarpPointer(400, 300);
    glutSetCursor(GLUT_CURSOR_NONE);

    glutMainLoop();
    return 0;
}
