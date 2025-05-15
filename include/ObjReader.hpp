/*
** EPITECH PROJECT, 2025
** ObjTest
** File description:
** ObjLib
*/

#pragma once

#include "Hittable.hpp"

#include <array>
#include <vector>
#include <string>
#include <iostream>
#include <fstream>
#include <sstream>

namespace objl {
	enum Type {
		TRIS,
		QUADS
	};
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
		Vec3 p4;
		Type type;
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

		Type getPointsFromLine(const std::string& line, std::array<size_t, 4> &pts) const {
			std::stringstream ifs(line.substr(1).c_str());
			std::string empty;
			size_t res = line.find('/');
			bool toParse = (res != std::string::npos);

			for (size_t i = 0; i < 4; i++) {
				if (ifs.eof() && i == 3)
					return TRIS;
				if (toParse) {
					ifs >> pts.at(i);
					ifs >> empty;
				} else
					ifs >> pts.at(i);
			}
			return QUADS;
		}

		bool handleMesh(size_t &i) {
			Mesh mesh;
			mesh.name = this->getName(i);
			std::vector<Vec3> points = this->ReadPoints(i);
			std::array<size_t, 4> tempPts = {0, 0, 0, 0};

			for (; i < this->files.size() && !this->files.at(i).starts_with('f'); i++) {}
			for (Vertex ver; i < this->files.size() && this->files.at(i).starts_with('f'); i++) {
				ver.type = getPointsFromLine(this->files.at(i), tempPts);
				if (tempPts[0] < (points.size() + 1) && tempPts[1] < (points.size() + 1) &&
					tempPts[2] < (points.size() + 1) && tempPts[3] < (points.size() + 1)) {
					ver.p1 = points.at(tempPts[0] - 1);
					ver.p2 = points.at(tempPts[1] - 1);
					ver.p3 = points.at(tempPts[2] - 1);
					ver.p4 = ver.type == QUADS ? points.at(tempPts[3] - 1) : Vec3(0, 0, 0);
				} else
					return false;
				mesh.vertices.push_back(ver);
			}
			this->objList.push_back(mesh);
			return true;
		}

		void getFile(std::ifstream &stream) {
			std::string line;
			while (std::getline(stream, line)) {
				if (line.empty())
					continue;
				std::erase(line, '\n');
				if (line.starts_with('#') || line.starts_with('/'))
					continue;
				this->files.push_back(line);
			}
			stream.close();
		}

		std::unique_ptr<rt::Hittable> createTris(const Vertex &ver) {
			rt::Point p1(ver.p1.x, ver.p1.y, ver.p1.z);
			rt::Point p2(ver.p2.x, ver.p2.y, ver.p2.z);
			rt::Point p3(ver.p3.x, ver.p3.y, ver.p3.z);
			std::unique_ptr<rt::Hittable> triangle = std::make_unique<rt::Triangle3D>(p1, p2, p3, rt::Color(255, 0, 0));
			return triangle;
		}

		std::unique_ptr<rt::Hittable> createQuads(const Vertex &ver) {
			rt::Point p1(ver.p1.x, ver.p1.y, ver.p1.z);
			rt::Point p2(ver.p2.x, ver.p2.y, ver.p2.z);
			rt::Point p3(ver.p3.x, ver.p3.y, ver.p3.z);
			rt::Point p4(ver.p4.x, ver.p4.y, ver.p4.z);
			std::unique_ptr<rt::Hittable> triangle = std::make_unique<rt::Triangle3D>(p1, p2, p3, rt::Color(255, 0, 0));
			return triangle;
		}

		void addObjs(std::vector<std::unique_ptr<rt::Hittable>> &objs) {
			for (Mesh mesh : this->objList)
				for (Vertex ver : mesh.vertices) {
					std::unique_ptr<rt::Hittable> triangle = ver.type == TRIS ? createTris(ver) : createQuads(ver);
					objs.push_back(std::move(triangle));
				}
		}

		bool ReadFile(const std::string& filePath, std::vector<std::unique_ptr<rt::Hittable>> &objs) {
			std::ifstream stream = std::ifstream(filePath);

			if (!stream.is_open()) {
				std::cerr << "Unable to open file: " << filePath << std::endl;
				return false;
			}
			getFile(stream);
			for (size_t i = 0; i < this->files.size();) {
				for (; i < this->files.size() && (!this->files.at(i).starts_with('o') &&
					!this->files.at(i).starts_with('v')); i++) {}
				if (!this->handleMesh(i))
					return false;
			}
			addObjs(objs);
			return true;
		}
	};

}

std::ostream& operator<<(std::ostream& os, const objl::Type& type) {
	if (type == objl::TRIS)
		os << "Tris\n";
	else
		os << "Quads\n";
	return os;
}

std::ostream& operator<<(std::ostream& os, const objl::Mesh& mesh) {
	os << "Mesh name : " << mesh.name << "\nPoints :\n";
	os << "----------------\n";
	for (objl::Vertex ver : mesh.vertices) {
		os << "Type :" << ver.type << "\n";
		os << "Point 1:" << ver.p1.x << " " << ver.p1.y << " " << ver.p1.z << "\n";
		os << "Point 2:" << ver.p2.x << " " << ver.p2.y << " " << ver.p2.z << "\n";
		os << "Point 3:" << ver.p3.x << " " << ver.p3.y << " " << ver.p3.z << "\n";
		if (ver.type == objl::QUADS)
			std::cerr << "Point 4:" << ver.p4.x << " " << ver.p4.y << " " << ver.p4.z << "\n";
		os << "----------------\n";
	}
	return os;
}
