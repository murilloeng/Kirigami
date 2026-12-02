#pragma once

//std
#include <cstdint>

//FEA
#include "FEA/inc/Model.hpp"

//Sections
#include "Sections/inc/Rectangle.hpp"

//Materials
#include "Materials/inc/Mechanic/Uniaxial.hpp"

class Kirigami : public fea::Model
{
public:
	//constructor
	Kirigami(void);

	//destructor
	~Kirigami(void) = default;

	//data
	uint32_t rings(uint32_t);
	uint32_t rings(void) const;

	uint32_t units(uint32_t);
	uint32_t units(void) const;

	uint32_t elements(uint32_t);
	uint32_t elements(void) const;

	double angle_offset(double);
	double angle_offset(void) const;

	double radius_inner(double);
	double radius_inner(void) const;

	double radius_outer(double);
	double radius_outer(void) const;

	double section_length(double);
	double section_length(void) const;

	sections::Rectangle& section(void);
	materials::Uniaxial& material(void);

private:
	//analysis
	void setup(void);
	void solve_static(void);
	void solve_dynamic(void);

	//data
	uint32_t m_rings;
	uint32_t m_units;
	uint32_t m_elements;
	double m_angle_offset;
	double m_radius_inner;
	double m_radius_outer;
	double m_section_length;
	sections::Rectangle m_section;
	materials::Uniaxial m_material;
};