//std
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

//FEA
#include "FEA/inc/Draw/Engine.hpp"

//Kirigami
#include "Kirigami/inc/Kirigami.hpp"

int main(void)
{
	try
	{
		//data
		Kirigami kirigami;
		kirigami.units(6);
		// kirigami.rings(31);
		//solve
		kirigami.setup();
		kirigami.solve_static();
		//draw
		fea::draw::Engine(&kirigami).start();
	}
	catch(const std::exception& exception)
	{
		printf("%s\n", exception.what());
	}
	//return
	return EXIT_SUCCESS;
}