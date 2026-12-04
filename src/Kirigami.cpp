//FEA
#include "FEA/inc/Mesh/Mesh.hpp"
#include "FEA/inc/Mesh/Elements/Mechanic/Beam3D.hpp"

#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/StaticNonlinear.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

//constructor
Kirigami::Kirigami(void) : 
	m_rings{4}, m_units{4}, m_refinement{5}, m_angle_offset{0}, m_radius_inner{1.50e-02}, m_radius_outer{3.00e-02}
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

uint32_t Kirigami::refinement(void) const
{
	return m_refinement;
}
uint32_t Kirigami::refinement(uint32_t elements)
{
	return m_refinement = elements;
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

sections::Rectangle& Kirigami::section(void)
{
	return m_section;
}
materials::Uniaxial& Kirigami::material(void)
{
	return m_material;
}

//analysis
void Kirigami::setup(void)
{
	//points
	for(uint32_t i = 0; i < m_rings; i++)
	{
		
	}
	//curves
	//geometry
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