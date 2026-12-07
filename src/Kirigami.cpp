//FEA
#include "FEA/inc/Geometry/Curve.hpp"
#include "FEA/inc/Geometry/Geometry.hpp"

#include "FEA/inc/Mesh/Mesh.hpp"
#include "FEA/inc/Mesh/Elements/Type.hpp"
#include "FEA/inc/Mesh/Elements/Mechanic/Beam3D.hpp"

#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/StaticNonlinear.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

//constructor
Kirigami::Kirigami(void) : 
	m_rings{4}, m_units{4}, m_beams{5}, m_angle_offset{0}, m_radius_inner{1.50e-02}, m_radius_outer{3.00e-02}, m_beams_length{1.00e-02}
{
	return;
}

//data
uint32_t Kirigami::rings(void) const
{
	return m_rings;
}
uint32_t Kirigami::rings(uint32_t rings)
{
	return m_rings = rings;
}

uint32_t Kirigami::units(void) const
{
	return m_units;
}
uint32_t Kirigami::units(uint32_t sections)
{
	return m_units = sections;
}

uint32_t Kirigami::beams(void) const
{
	return m_beams;
}
uint32_t Kirigami::beams(uint32_t beams)
{
	return m_beams = beams;
}
double Kirigami::thickness(void) const
{
	return m_thickness;
}
double Kirigami::thickness(double thickness)
{
	return m_thickness = thickness;
}

double Kirigami::angle_offset(void) const
{
	return m_angle_offset;
}
double Kirigami::angle_offset(double angle_offset)
{
	return m_angle_offset = angle_offset;
}

double Kirigami::radius_inner(void) const
{
	return m_radius_inner;
}
double Kirigami::radius_inner(double radius_inner)
{
	return m_radius_inner = radius_inner;
}

double Kirigami::radius_outer(void) const
{
	return m_radius_outer;
}
double Kirigami::radius_outer(double radius_outer)
{
	return m_radius_outer = radius_outer;
}

double Kirigami::beams_length(void) const
{
	return m_beams_length;
}
double Kirigami::beams_length(double section_length)
{
	return m_beams_length = section_length;
}
materials::Uniaxial& Kirigami::material(void)
{
	return m_material;
}

//analysis
void Kirigami::setup(void)
{
	//data
	const uint32_t nu = m_units;
	const double lb = m_beams_length;
	const double r1 = m_radius_inner;
	const double r2 = m_radius_outer;
	//points
	m_geometry->create_point(0, 0, 0);
	for(uint32_t i = 0; i < m_rings; i++)
	{
		//radius
		const double ri = r1 + (r2 - r1) * (i + 0.5) / m_rings;
		//angles
		const double ai = lb / ri;
		for(uint32_t j = 0; j < m_units; j++)
		{
			const double tj = 2 * M_PI * j / nu - ai / 2;
			m_geometry->create_point(ri * cos(tj +  0), ri * sin(tj +  0), 0);
			m_geometry->create_point(ri * cos(tj + ai), ri * sin(tj + ai), 0);
		}
	}
	//curves
	for(uint32_t i = 0; i < m_rings; i++)
	{
		for(uint32_t j = 0; j < m_units; j++)
		{
			m_geometry->create_arc(2 * nu * i + 2 * j + 1, 0, 2 * nu * i + 2 * j + 2);
		}
	}
	for(fea::geometry::Curve* curve : m_geometry->curves())
	{
		curve->structured(m_beams);
		curve->element_type(fea::mesh::elements::Type::Beam3D);
	}
	//geometry
	m_geometry->generate_mesh();
	//elements
	m_section.height(m_thickness);
	m_section.width((m_radius_outer - m_radius_inner) / m_rings);
	for(fea::mesh::elements::Element* element : m_mesh->elements())
	{
		((fea::mesh::elements::Beam3D*) element)->section(&m_section);
		((fea::mesh::elements::Beam3D*) element)->material(&m_material);
	}
	//joints
	//supports
	//loads
	//solver
	m_analysis->solver_static_nonlinear()->enable();
}
void Kirigami::solve_static(void)
{
	//setup
	//solve
	solve();
}
void Kirigami::solve_dynamic(void)
{
	//setup
	//solve
	solve();
}