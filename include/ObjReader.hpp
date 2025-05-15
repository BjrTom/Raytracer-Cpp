/*
** EPITECH PROJECT, 2025
** ObjTest
** File description:
** ObjLib
*/

#pragma once

#include <array>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <memory>
#include <sstream>

namespace objl {
	// v
	struct Vec3 {
		float x;
		float y;
		float z;
	};
	// f
	struct Vertex {
		Vec3 p1;
		Vec3 p2;
		Vec3 p3;
	};
	// object
	struct Mesh {
		std::string name;
		std::vector<Vertex> vertices;
	};

	class Loader {
	private:
		std::vector<std::string> files;
		std::vector<Mesh> objList;
	public:
		Loader() {}
		~Loader() {}

		std::vector<Mesh> getMeshes() {
			return this->objList;
		}

		std::string getName(size_t &i) const {
			std::string ret;
			if (this->files.at(i).starts_with('o')) {
				ret = this->files.at(i).substr(2, this->files.at(i).length() - 1);
				i++;
				return ret;
			}
			return ret;
		}

		std::vector<Vec3> ReadPoints(size_t &i) const {
			std::vector<Vec3> points;

			for (; i < this->files.size() && !this->files.at(i).starts_with('v'); i++) {}
			for (Vec3 temp = {0, 0, 0}; i < this->files.size() && this->files.at(i).starts_with('v'); i++) {
				std::stringstream ifs(this->files.at(i).substr(1).c_str());
				ifs >> temp.x >> temp.y >> temp.z;
				points.push_back(temp);
			}
			return points;
		}

		void getPointsFromLine(const std::string& line, size_t &x, size_t &y, size_t &z) const {
			std::stringstream ifs(line.substr(1).c_str());
			std::array<std::reference_wrapper<size_t>, 3> temp = {x, y, z};
			std::string empty;
			size_t res = line.find('/');
			bool toParse = (res != std::string::npos);

			for (size_t i = 0; i < 3; i++) {
				if (toParse) {
					ifs >> temp.at(i);
					ifs >> empty;
				} else
					ifs >> temp.at(i);
			}
		}

		bool handleMesh(size_t &i) {
			Mesh mesh;
			mesh.name = this->getName(i);
			std::vector<Vec3> points = this->ReadPoints(i);
			size_t x, y, z = 0;

			for (; i < this->files.size() && !this->files.at(i).starts_with('f'); i++) {}
			for (Vertex temp; i < this->files.size() && this->files.at(i).starts_with('f'); i++) {
				getPointsFromLine(this->files.at(i), x, y, z);
				if ((x - 1) < points.size() && (y - 1) < points.size() && (z - 1) < points.size()) {
					temp.p1 = points.at(x - 1);
					temp.p2 = points.at(y - 1);
					temp.p3 = points.at(z - 1);
				} else
					return false;
				mesh.vertices.push_back(temp);
			}
			this->objList.push_back(mesh);
			return true;
		}

		bool ReadFile(const std::string& filePath) {
			std::ifstream stream = std::ifstream(filePath);
			std::string line;

			if (stream.is_open()) {
				while (std::getline(stream, line)) {
					if (line.empty())
						continue;
					std::erase(line, '\n');
					if (line.starts_with('#') || line.starts_with('/'))
						continue;
					this->files.push_back(line);
				}
				stream.close();
				for (size_t i = 0; i < this->files.size();) {
					for (; i < this->files.size() && (!this->files.at(i).starts_with('o') &&
						!this->files.at(i).starts_with('v')); i++) {
					}
					if (!this->handleMesh(i))
						return false;
				}
				return true;
			} else {
				std::cerr << "Unable to open file: " << filePath << std::endl;
				return false;
			}
		}
	};

}

std::ostream& operator<<(std::ostream& os, const objl::Mesh& mesh) {
	os << "Mesh name : " << mesh.name << "\nPoints :\n";
	os << "----------------\n";
	for (objl::Vertex temp : mesh.vertices) {
		os << "Point 1:" << temp.p1.x << " " << temp.p1.y << " " << temp.p1.z << "\n";
		os << "Point 2:" << temp.p2.x << " " << temp.p2.y << " " << temp.p2.z << "\n";
		os << "Point 3:" << temp.p3.x << " " << temp.p3.y << " " << temp.p3.z << "\n";
		os << "----------------\n";
	}
	os << std::endl;
	return os;
}
