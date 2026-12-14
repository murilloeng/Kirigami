//FEA
#include "FEA/inc/Geometry/Curve.hpp"
#include "FEA/inc/Geometry/Geometry.hpp"

#include "FEA/inc/Mesh/Mesh.hpp"
#include "FEA/inc/Mesh/Nodes/Node.hpp"
#include "FEA/inc/Mesh/Nodes/DOF.hpp"
#include "FEA/inc/Mesh/Joints/Type.hpp"
#include "FEA/inc/Mesh/Elements/Type.hpp"
#include "FEA/inc/Mesh/Elements/Mechanic/Beam3D.hpp"

#include "FEA/inc/Boundary/Boundary.hpp"

#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/StaticNonlinear.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

//constructor
Kirigami::Kirigami(void) : 
	m_rings{4}, m_units{4}, m_beams{5}, m_thickness{1.00e-04}, m_angle_offset{0}, m_radius_inner{1.50e-02}, m_radius_outer{3.00e-02}, m_beams_length{1.00e-02}
{
	m_material.yield_stress(4.00e+06);
	m_material.elastic_modulus(4.00e+09);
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
void Kirigami::check(void)
{
	fea::Model::check();
	if(m_beams_length > 2 * M_PI * m_radius_inner / m_units)
	{
		throw std::runtime_error("Error: Kirigami beam length is too large!");
	}
}
void Kirigami::create(void)
{
	//geometry
	create_points();
	create_curves();
	m_geometry->generate_mesh();
	//mesh
	create_loads();
	create_joints();
	create_elements();
	create_supports();
}
void Kirigami::solve_static(void)
{
	//setup
	m_analysis->solver_static_nonlinear()->enable();
	m_analysis->solver_static_nonlinear()->load_combination(0);
	m_analysis->solver_static_nonlinear()->watch_dof().node(0);
	m_analysis->solver_static_nonlinear()->watch_dof().dof(fea::mesh::nodes::DOF::Translation_3);
	m_analysis->solver_static_nonlinear()->continuation().type(math::solvers::Continuation::Type::MinimalNorm);
	//solve
	solve();
	m_analysis->solver_static_nonlinear()->save("data/data.txt", {{0, fea::mesh::nodes::DOF::Translation_3}});
}
void Kirigami::solve_dynamic(void)
{
	//setup
	//solve
	solve();
}

//create
void Kirigami::create_loads(void)
{
	m_boundary->create_load_combination(0, false, 1);
	m_boundary->create_load_case(0, fea::mesh::nodes::DOF::Translation_3, 1.00e+01);
}
void Kirigami::create_points(void)
{
	const double ad = m_angle_offset;
	const double r1 = m_radius_inner;
	const double r2 = m_radius_outer;
	const double lb = m_beams_length;
	m_geometry->create_point(0, 0, 0);
	for(uint32_t i = 0; i < m_rings; i++)
	{
		//data
		const double qi = ad * i / m_units;
		const double ri = r1 + (r2 - r1) * (i + 0.5) / m_rings;
		//units
		const double ai = lb / ri;
		for(uint32_t j = 0; j < m_units; j++)
		{
			const double tj = 2 * M_PI * j / m_units - ai / 2 + qi;
			m_geometry->create_point(ri * cos(tj +  0), ri * sin(tj +  0), 0);
			m_geometry->create_point(ri * cos(tj + ai), ri * sin(tj + ai), 0);
		}
	}
}
void Kirigami::create_curves(void)
{
	for(uint32_t i = 0; i < m_rings; i++)
	{
		for(uint32_t j = 0; j < m_units; j++)
		{
			m_geometry->create_arc(2 * m_units * i + 2 * j + 1, 0, 2 * m_units * i + 2 * j + 2);
		}
	}
	for(fea::geometry::Curve* curve : m_geometry->curves())
	{
		curve->structured(m_beams);
		curve->element_type(fea::mesh::elements::Type::Beam3D);
	}
}
void Kirigami::create_joints(void)
{
	/*
	Rigid3D joints use Lagrange multipliers without redundancy handling, so the rigid links must form a tree (no closed loops):
	- every gap (end of unit j to start of unit j + 1) is linked in all rings
	- the center node is linked only to the end node of each even gap of ring 0 (linking the start node too closes a triangle)
	- consecutive rings are linked by a single link, end node of ring i to end node of ring i + 1, at gaps with (i + j) odd
	  (a second start to start link closes a rectangle)
	*/
	const uint32_t nu = m_units;
	for(uint32_t i = 0; i < m_rings; i++)
	{
		for(uint32_t j = 0; j < m_units; j++)
		{
			const uint32_t n1 = 2 * nu * (i + 0) + 2 * ((j + 0) % nu) + 2;
			const uint32_t n2 = 2 * nu * (i + 0) + 2 * ((j + 1) % nu) + 1;
			const uint32_t n3 = 2 * nu * (i + 1) + 2 * ((j + 0) % nu) + 2;
			m_mesh->create_joint(fea::mesh::joints::Type::Rigid3D, {n1, n2});
			if(i == 0 && j % 2 == 0) m_mesh->create_joint(fea::mesh::joints::Type::Rigid3D, {0, n1});
			if(i + 1 != m_rings && (i + j) % 2 == 1) m_mesh->create_joint(fea::mesh::joints::Type::Rigid3D, {n1, n3});
		}
	}
}
void Kirigami::create_elements(void)
{
	//data
	const uint32_t nr = m_rings;
	const double ts = m_thickness;
	const double r1 = m_radius_inner;
	const double r2 = m_radius_outer;
	const double ws = (r2 - r1) / nr;
	//section
	m_section.width(ts);
	m_section.height(ws);
	//elements
	m_section.compute();
	for(fea::mesh::elements::Element* element : m_mesh->elements())
	{
		((fea::mesh::elements::Beam3D*) element)->section(&m_section);
		((fea::mesh::elements::Beam3D*) element)->material(&m_material);
	}
}
void Kirigami::create_supports(void)
{
	/*
	outer ring nodes are pinned:
	- the end node of each gap is fully pinned
	- the start node is rigidly linked to the end node, so pinning its three translations would be redundant:
	  it is pinned out of plane and in the in-plane direction least aligned with the gap (the other one follows from the link)
	*/
	const uint32_t nu = m_units;
	const uint32_t nr = m_rings;
	for(uint32_t j = 0; j < nu; j++)
	{
		const uint32_t n1 = 2 * nu * (nr - 1) + 2 * ((j + 0) % nu) + 2;
		const uint32_t n2 = 2 * nu * (nr - 1) + 2 * ((j + 1) % nu) + 1;
		const double* x1 = m_mesh->node(n1)->position();
		const double* x2 = m_mesh->node(n2)->position();
		const bool gap_x = fabs(x2[0] - x1[0]) >= fabs(x2[1] - x1[1]);
		m_boundary->create_support(n1, fea::mesh::nodes::DOF::Translation_1);
		m_boundary->create_support(n1, fea::mesh::nodes::DOF::Translation_2);
		m_boundary->create_support(n1, fea::mesh::nodes::DOF::Translation_3);
		m_boundary->create_support(n2, fea::mesh::nodes::DOF::Translation_3);
		m_boundary->create_support(n2, gap_x ? fea::mesh::nodes::DOF::Translation_2 : fea::mesh::nodes::DOF::Translation_1);
	}
}