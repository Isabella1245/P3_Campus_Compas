// #include "catch/catch_amalgamated.hpp"
// #include <iostream>
// #include <string>
// #include "Graph.h"
// #include "Student.h"
// #include "Class.h"
// #include "CampusCompass.h"
//
// // change if you choose to use a different header name
// #include "CampusCompass.h"
//
// using namespace std;
//
// // the syntax for defining a test is below. It is important for the name to be
// // unique, but you can group multiple tests with [tags]. A test can have
// // [multiple][tags] using that syntax.
// TEST_CASE("5 incorrect commands", "[tag]") {
//     CampusCompass compass("data/edges.csv", "data/classes.csv");
//     std::string command1 = "insert \"isabe11a\" 12345678 1 1 COT3100"; //name with numbers in it
//     std::string command2 = "remove 876521"; //invalid number of digits in id
//     std::string command3 = "insert \"isabella\" 12345678 1 1 cot3100"; //incorrectly formatted class code
//     std::string command4 = "insert \"isabella\" 12345678 1 0"; //student must be enrolled in at least 1 class
//     std::string correct_command = "insert \"isabella\" 12345678 1 1 COT3100";
//     std::string command5 = "insert \"john smith\" 12345678 1 1 COP3502"; //duplicate ids not allowed
//
//     REQUIRE(compass.ParseCommand(command1) == false);
//     REQUIRE(compass.ParseCommand(command2) == false);
//     REQUIRE(compass.ParseCommand(command3) == false);
//     REQUIRE(compass.ParseCommand(command4) == false);
//     REQUIRE(compass.ParseCommand(correct_command) == true);
//     REQUIRE(compass.ParseCommand(command5) == false);
// }
//
// TEST_CASE("3 edge cases", "[tag]") {
//    CampusCompass compass("data/edges.csv", "data/classes.csv");
//     std::string command1 = "remove 12345678"; //remove student that doesn't exist
//     std::string command2 = "removeClass PHI1680"; //remove class that doesnt exist
//     std::string correct_command = "insert \"isabella\" 12345678 1 1 COT3100";
//     std::string command3 = "replaceClass 12345678 COP3502 COP3503"; //replace class that student is not enrolled in
//
//     REQUIRE(compass.ParseCommand(command1) == false);
//     REQUIRE(compass.ParseCommand(command2) == false);
//     REQUIRE(compass.ParseCommand(correct_command) == true);
//     REQUIRE(compass.ParseCommand(command3) == false);
// }
//
// TEST_CASE("dropCl, removeCl, and replaceCl commands test", "[tag]") {
//     CampusCompass compass("data/edges.csv", "data/classes.csv");
//     std::string insertCommand = "insert \"isabella\" 12345678 1 6 COP3502 COP3503 COT3100 PHY2048 PHY2049 STA3032";
//     std::string dropClass = "dropClass 12345678 PHY2049";
//     std::string replaceClass = "replaceClass 12345678 PHY2048 PHY2049";
//     std::string removeClass = "removeClass PHY2049";
//
//     REQUIRE(compass.ParseCommand(insertCommand) == true);
//     REQUIRE(compass.ParseCommand(dropClass) == true);
//     REQUIRE(compass.ParseCommand(replaceClass) == true);
//     REQUIRE(compass.ParseCommand(removeClass) == true);
// }
//
// TEST_CASE("printShortestEdges", "[tag]") {
//     CampusCompass compass("data/edges.csv", "data/classes.csv");
//
//     std::string insertCommand = "insert \"isabella\" 12345678 1 1 COT3100";
//     std::string successfulShortestEdges = "printShortestEdges 12345678";
//     std::string cut_off_hume = "toggleEdgesClosure 3 1 2 1 4 1 50";
//     std::string unsuccessfulShortestEdges = "printShortestEdges 12345678";
//
//     REQUIRE(compass.ParseCommand(insertCommand) == true);
//     REQUIRE(compass.ParseCommand(successfulShortestEdges) == true);
//     REQUIRE(compass.printShortestEdges(12345678).second.at(0) == 25);
//     REQUIRE(compass.ParseCommand(cut_off_hume) == true);
//     REQUIRE(compass.ParseCommand(unsuccessfulShortestEdges) == true);
//     REQUIRE(compass.printShortestEdges(12345678).second.at(0) == -1);
//
// }