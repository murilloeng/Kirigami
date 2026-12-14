//std
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

//FEA
#include "FEA/inc/Draw/Engine.hpp"
#include "FEA/inc/Mesh/Nodes/DOF.hpp"
#include "FEA/inc/Analysis/Analysis.hpp"
#include "FEA/inc/Analysis/Solvers/StaticNonlinear.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

int main(void)
{
	try
	{
		//data
		Kirigami kirigami;
		kirigami.units(6);
		kirigami.rings(10);
		materials::Mechanic::inelastic(false);
		kirigami.analysis()->solver_static_nonlinear()->step_max(800);
		kirigami.analysis()->solver_static_nonlinear()->stop_criteria().load_max(2);
		kirigami.analysis()->solver_static_nonlinear()->stop_criteria().add_type(math::solvers::StopCriteria::Type::LoadLimitMaximum);
		//solve
		kirigami.create();
		kirigami.solve_static();
		//draw
		fea::draw::Engine(&kirigami).start();
		fea::draw::Engine::plot("data/plot.gp");
	}
	catch(const std::exception& exception)
	{
		printf("%s\n", exception.what());
	}
	//return
	return EXIT_SUCCESS;
}