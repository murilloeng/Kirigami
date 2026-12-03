//FEA
#include "FEA/inc/Mesh/Mesh.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

//constructor
Kirigami::Kirigami(void) : 
	m_rings{4}, m_units{4}, m_elements{5}, m_angle_offset{0}, m_radius_inner{1.50e-02}, m_radius_outer{3.00e-02}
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

uint32_t Kirigami::elements(void) const
{
	return m_elements;
}
uint32_t Kirigami::elements(uint32_t elements)
{
	return m_elements = elements;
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

double Kirigami::section_length(void) const
{
	return m_section_length;
}
double Kirigami::section_length(double section_length)
{
	return m_section_length = section_length;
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
	//nodes
	for(uint32_t i = 0; i < m_rings; i++)
	{
		
	}
	//joints : todo
	//elements : todo
}
void Kirigami::solve_static(void)
{
	return;
}
void Kirigami::solve_dynamic(void)
{
	return;
}