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

	uint32_t beams(uint32_t);
	uint32_t beams(void) const;

	double thickness(double);
	double thickness(void) const;

	double angle_offset(double);
	double angle_offset(void) const;

	double radius_inner(double);
	double radius_inner(void) const;

	double radius_outer(double);
	double radius_outer(void) const;

	double beams_length(double);
	double beams_length(void) const;

	materials::Uniaxial& material(void);

	//analysis
	void check(void);
	void create(void);
	void solve_static(void);
	void solve_dynamic(void);

private:
	//create
	void create_loads(void);
	void create_points(void);
	void create_curves(void);
	void create_joints(void);
	void create_elements(void);
	void create_supports(void);

	//data
	uint32_t m_rings;
	uint32_t m_units;
	uint32_t m_beams;
	double m_thickness;
	double m_angle_offset;
	double m_radius_inner;
	double m_radius_outer;
	double m_beams_length;
	sections::Rectangle m_section;
	materials::Uniaxial m_material;
};