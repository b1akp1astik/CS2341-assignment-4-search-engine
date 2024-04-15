#define CATCH_CONFIG_RUNNER
#include "catch.hpp"
#include "catch_tests.h"

int CatchTests()
{
    //This line of code causes the Catch library to
    //run the tests in the project.
    return Catch::Session().run();
}