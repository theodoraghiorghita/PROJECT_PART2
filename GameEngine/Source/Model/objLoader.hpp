#pragma once

#include <vector>

#include <glew/glew.h>
#include <glfw/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "mesh.hpp"

#if defined(_WIN32)
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace MeshLoadingHelpers
{
#pragma region Helper functions
    static inline int parseInt(const char* s, size_t n)
    {
        int sign = 1;
        if (*s == '-')
        {
            sign = -1; ++s; --n;
        }

        int value = 0;
        while (n-- && *s >= '0' && *s <= '9')
        {
            value = value * 10 + (*s - '0');
            ++s;
        }
        return value * sign;
    }

    static inline float parseFloat(const char* s, size_t n)
    {
        int sign = 1;
        if (*s == '-')
        {
            sign = -1; ++s; --n;
        }

        float value = 0.0f;
        while (n && *s >= '0' && *s <= '9')
        {
            value = value * 10.0f + (*s - '0');
            ++s; --n;
        }

        if (n && *s == '.')
        {
            ++s; --n;
            float frac = 0.0f;
            float base = 0.1f;
            while (n && *s >= '0' && *s <= '9')
            {
                frac += (*s - '0') * base;
                base *= 0.1f;
                ++s; --n;
            }
            value += frac;
        }

        return value * sign;
    }

    static inline int resolveIndex(int idx, int size)
    {
        if (idx == 0) return -1; // invalid OBJ index

        int resolved = (idx > 0) ? (idx - 1) : (size + idx);

        if (resolved < 0 || resolved >= size)
            return -1; // invalid after resolving

        return resolved;
    }

    static inline void appendFaceTriangles(
        const std::vector<int>& faceIndices,
        const std::vector<Vertex>& vertices,
        std::vector<int>& indices)
    {
        if (faceIndices.size() < 3)
            return;

        if (faceIndices.size() == 4)
        {
            const glm::vec3 diagonal02 = vertices[faceIndices[2]].pos - vertices[faceIndices[0]].pos;
            const glm::vec3 diagonal13 = vertices[faceIndices[3]].pos - vertices[faceIndices[1]].pos;
            const float length02 = glm::dot(diagonal02, diagonal02);
            const float length13 = glm::dot(diagonal13, diagonal13);

            if (length02 < length13)
            {
                indices.push_back(faceIndices[0]);
                indices.push_back(faceIndices[1]);
                indices.push_back(faceIndices[2]);
                indices.push_back(faceIndices[0]);
                indices.push_back(faceIndices[2]);
                indices.push_back(faceIndices[3]);
            }
            else
            {
                indices.push_back(faceIndices[0]);
                indices.push_back(faceIndices[1]);
                indices.push_back(faceIndices[3]);
                indices.push_back(faceIndices[1]);
                indices.push_back(faceIndices[2]);
                indices.push_back(faceIndices[3]);
            }
            return;
        }

        for (size_t i = 2; i < faceIndices.size(); ++i)
        {
            indices.push_back(faceIndices[0]);
            indices.push_back(faceIndices[i - 1]);
            indices.push_back(faceIndices[i]);
        }
    }

    static inline int checkedMeshIndex(size_t index)
    {
        if (index > static_cast<size_t>((std::numeric_limits<int>::max)()))
            throw std::overflow_error("Mesh exceeds the range of signed int indices");

        return static_cast<int>(index);
    }
#pragma endregion

#pragma region Vertex cache
    struct VertexKey {
        int p, t, n;
        bool operator==(VertexKey const& o) const {
            return p == o.p && t == o.t && n == o.n;
        }
    };

    struct FastVertexCache {
        struct Entry {
            VertexKey key;
            int index;
            bool used = false;
        };

        std::vector<Entry> table;
        size_t capacity;
        size_t count;

        FastVertexCache(size_t cap = 1 << 20) {
            capacity = 1;
            while (capacity < cap) capacity <<= 1;
            table.resize(capacity);
            count = 0;
        }

        inline size_t hash(const VertexKey& k) const {
            return ((size_t)k.p * 73856093u) ^
                ((size_t)k.t * 19349663u) ^
                ((size_t)k.n * 83492791u);
        }

        void rehash() {
            size_t newCapacity = capacity * 2;
            std::vector<Entry> newTable(newCapacity);

            for (auto& e : table) {
                if (!e.used) continue;

                size_t idx = hash(e.key) & (newCapacity - 1);

                while (newTable[idx].used) {
                    idx = (idx + 1) & (newCapacity - 1);
                }

                newTable[idx] = e;
            }

            table.swap(newTable);
            capacity = newCapacity;
        }

        inline int findOrInsert(const VertexKey& key, int newIndex, bool& inserted) {
            if (count * 10 >= capacity * 7) {
                // load factor > 0.7
                rehash();
            }

            size_t idx = hash(key) & (capacity - 1);

            while (true) {
                if (!table[idx].used) {
                    table[idx].used = true;
                    table[idx].key = key;
                    table[idx].index = newIndex;
                    count++;
                    inserted = true;
                    return newIndex;
                }

                if (table[idx].key.p == key.p &&
                    table[idx].key.t == key.t &&
                    table[idx].key.n == key.n) {
                    inserted = false;
                    return table[idx].index;
                }

                idx = (idx + 1) & (capacity - 1);
            }
        }
    };
#pragma endregion

#pragma region Mapped file
    struct MappedFile {
#if defined(_WIN32)
        HANDLE file = INVALID_HANDLE_VALUE;
        HANDLE mapping = nullptr;
#else
        int file = -1;
#endif
        const char* data = nullptr;
        size_t size = 0;
        bool isMapped = false;

        MappedFile() = default;
        MappedFile(const MappedFile&) = delete;
        MappedFile& operator=(const MappedFile&) = delete;

        bool open(const std::string& path) {
            close();

#if defined(_WIN32)
            file = CreateFileA(
                path.c_str(),
                GENERIC_READ,
                FILE_SHARE_READ,
                NULL,
                OPEN_EXISTING,
                FILE_ATTRIBUTE_NORMAL,
                NULL
            );

            if (file == INVALID_HANDLE_VALUE)
                return false;

            LARGE_INTEGER fileSize;
            if (!GetFileSizeEx(file, &fileSize))
            {
                close();
                return false;
            }

            if (fileSize.QuadPart < 0 ||
                static_cast<std::uintmax_t>(fileSize.QuadPart) >(std::numeric_limits<size_t>::max)())
            {
                close();
                return false;
            }

            size = static_cast<size_t>(fileSize.QuadPart);
            if (size == 0)
            {
                data = emptyBuffer();
                return true;
            }

            mapping = CreateFileMappingA(file, NULL, PAGE_READONLY, 0, 0, NULL);
            if (!mapping)
            {
                close();
                return false;
            }

            data = (const char*)MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, 0);
            if (!data)
            {
                close();
                return false;
            }

            isMapped = true;
            return true;
#else
            file = ::open(path.c_str(), O_RDONLY);
            if (file < 0)
                return false;

            struct stat fileInfo;
            if (fstat(file, &fileInfo) != 0 || fileInfo.st_size < 0 ||
                static_cast<std::uintmax_t>(fileInfo.st_size) >(std::numeric_limits<size_t>::max)())
            {
                close();
                return false;
            }

            size = static_cast<size_t>(fileInfo.st_size);
            if (size == 0)
            {
                data = emptyBuffer();
                return true;
            }

            void* view = mmap(nullptr, size, PROT_READ, MAP_PRIVATE, file, 0);
            if (view == MAP_FAILED)
            {
                close();
                return false;
            }

            data = static_cast<const char*>(view);
            isMapped = true;
            return true;
#endif
        }

        void close() {
#if defined(_WIN32)
            if (isMapped && data) UnmapViewOfFile(data);
            if (mapping) CloseHandle(mapping);
            if (file != INVALID_HANDLE_VALUE) CloseHandle(file);
#else
            if (isMapped && data) munmap(const_cast<char*>(data), size);
            if (file >= 0) ::close(file);
#endif
            data = nullptr;
            size = 0;
            isMapped = false;
#if defined(_WIN32)
            mapping = nullptr;
            file = INVALID_HANDLE_VALUE;
#else
            file = -1;
#endif
        }

        ~MappedFile() {
            close();
        }

    private:
        static const char* emptyBuffer()
        {
            static const char empty = '\0';
            return &empty;
        }
    };
#pragma endregion
}

class ObjLoader
{
private:
    const static bool deduplicateVertices = false;

    static void addVertex(std::vector<Vertex>& vertices,
        const std::vector<glm::vec3>& positions,
        const std::vector<glm::vec3>& normals,
        const std::vector<glm::vec2>& texcoords,
        int pIdx, int nIdx, int tIdx)
    {
        if (tIdx >= 0 && nIdx >= 0)
        {
            vertices.emplace_back(positions[pIdx], normals[nIdx], texcoords[tIdx]);
        }
        else if (tIdx >= 0)
        {
            vertices.emplace_back(positions[pIdx], texcoords[tIdx]);
        }
        else if (nIdx >= 0)
        {
            vertices.emplace_back(positions[pIdx], normals[nIdx]);
        }
        else
        {
            vertices.emplace_back(positions[pIdx]);
        }
    }
public:
    Mesh loadObj(const std::string& filename)
    {
        MeshLoadingHelpers::MappedFile file;
        if (!file.open(filename)) {
            std::cout << "Failed to open file\n";
            std::terminate();
        }

        const char* data = file.data;
        const char* end = data + file.size;

        size_t size = file.size;

        static std::vector<Vertex> vertices;
        static std::vector<int> indices;
        static std::vector<glm::vec3> positions;
        static std::vector<glm::vec3> normals;
        static std::vector<glm::vec2> texcoords;

        vertices.clear();
        indices.clear();
        positions.clear();
        normals.clear();
        texcoords.clear();

        positions.reserve(size / 20);
        normals.reserve(size / 40);
        texcoords.reserve(size / 40);
        vertices.reserve(size / 10);
        indices.reserve(size / 5);

        MeshLoadingHelpers::FastVertexCache cache(1 << 20);
        std::vector<int> faceIndices;
        faceIndices.reserve(4);

        while (data < end)
        {
            const char* lineStart = data;
            while (data < end && *data != '\n') data++;
            const char* lineEnd = data;

            if (data < end) data++; // skip newline
            if (lineEnd == lineStart) continue;
            if (*lineStart == '#') continue;

            // Parse vertices, normals, texcoords
            if (lineStart[0] == 'v' && (lineStart[1] == ' ' || lineStart[1] == '\t'))
            {
                const char* p = lineStart + 1;
                while (*p == ' ' || *p == '\t') ++p;
                const char* a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float x = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, x);
                while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float y = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, y);
                while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float z = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, z);
                positions.emplace_back(x, y, z);
            }
            else if (lineStart[0] == 'v' && lineStart[1] == 'n')
            {
                const char* p = lineStart + 2;
                while (*p == ' ' || *p == '\t') ++p;
                const char* a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float x = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, x);
                while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float y = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, y);
                while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float z = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, z);
                normals.emplace_back(x, y, z);
            }
            else if (lineStart[0] == 'v' && lineStart[1] == 't')
            {
                const char* p = lineStart + 2;
                while (*p == ' ' || *p == '\t') ++p;
                const char* a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float u = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, u);
                while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                float v = MeshLoadingHelpers::parseFloat(a, p - a);
                //fast_float::from_chars(a, p, v);
                texcoords.emplace_back(u, v);
            }
            else if (lineStart[0] == 'f')
            {
                const char* p = lineStart + 1;
                while (*p == ' ' || *p == '\t') ++p;
                faceIndices.clear();

                while (p < lineEnd)
                {
                    int pIdx = 0, tIdx = 0, nIdx = 0;
                    const char* a = p; while (p < lineEnd && *p != '/' && *p != ' ' && *p != '\t') ++p;
                    pIdx = MeshLoadingHelpers::parseInt(a, p - a);

                    if (p < lineEnd && *p == '/')
                    {
                        ++p;
                        if (*p == '/')
                        {
                            ++p; a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                            nIdx = MeshLoadingHelpers::parseInt(a, p - a);
                        }
                        else
                        {
                            a = p; while (p < lineEnd && *p != '/' && *p != ' ' && *p != '\t') ++p;
                            tIdx = MeshLoadingHelpers::parseInt(a, p - a);
                            if (p < lineEnd && *p == '/')
                            {
                                ++p; a = p; while (p < lineEnd && *p != ' ' && *p != '\t') ++p;
                                nIdx = MeshLoadingHelpers::parseInt(a, p - a);
                            }
                        }
                    }

                    pIdx = MeshLoadingHelpers::resolveIndex(pIdx, (int)positions.size());
                    tIdx = (tIdx != 0) ? MeshLoadingHelpers::resolveIndex(tIdx, (int)texcoords.size()) : -1;
                    nIdx = (nIdx != 0) ? MeshLoadingHelpers::resolveIndex(nIdx, (int)normals.size()) : -1;

                    if (pIdx < 0) continue; // skip malformed

                    int finalIndex = 0;

                    if (deduplicateVertices)
                    {
                        MeshLoadingHelpers::VertexKey key{ pIdx, tIdx, nIdx };
                        bool inserted;
                        finalIndex = cache.findOrInsert(key, MeshLoadingHelpers::checkedMeshIndex(vertices.size()), inserted);

                        if (inserted)
                        {
                            addVertex(vertices, positions, normals, texcoords, pIdx, nIdx, tIdx);
                        }
                    }
                    else
                    {
                        finalIndex = MeshLoadingHelpers::checkedMeshIndex(vertices.size());
                        addVertex(vertices, positions, normals, texcoords, pIdx, nIdx, tIdx);
                    }

                    faceIndices.push_back(finalIndex);

                    while (p < lineEnd && (*p == ' ' || *p == '\t')) ++p;
                }

                MeshLoadingHelpers::appendFaceTriangles(faceIndices, vertices, indices);
            }
        }

        return Mesh(vertices, indices);
    }

    Mesh loadObj(const std::string& filename, std::vector<Texture> textures)
    {
        Mesh mesh = loadObj(filename);
        mesh.setTextures(textures);

        return mesh;
    }
};