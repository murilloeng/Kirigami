//std
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

//Kirigami
#include "Kirigami/inc/kirigami.hpp"

int main(void)
{
	try
	{
		kirigami::analysis();
	}
	catch(const std::exception& exception)
	{
		printf("%s\n", exception.what());
	}
	//return
	return EXIT_SUCCESS;
}