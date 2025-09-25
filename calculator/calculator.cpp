#include <iostream>
#include <string>
#include <cmath>
#include <boost/program_options.hpp>

const double PI = 3.14159265358979323846;
namespace po = boost::program_options;

double degreesToRadians(double degrees) {
    return degrees * PI / 180.0;
}

int main(int argc, char* argv[]) {
    std::string operation;
    std::string mode = "radians";
    double operand = 0.0;
	
    po::options_description desc("Тригонометрический калькулятор\n\nДопустимые опции");
    desc.add_options()
        ("help,h", "Показать справку по использованию")
        ("operation,o", po::value<std::string>(&operation)->required(), 
            "Операция: sin (синус) или cos (косинус)")
        ("mode,m", po::value<std::string>(&mode), 
            "Режим вычислений: radians (по умолчанию) или degrees")
        ("operand", po::value<double>(&operand)->required(), 
            "Операнд (число)")
    ;

    po::positional_options_description p;
    p.add("operand", 1); 

    po::variables_map vm;

    try {
        po::store(po::command_line_parser(argc, argv)
            .options(desc)
            .positional(p)
            .run(), 
            vm);

        if (vm.count("help")) {
            std::cout << desc << std::endl;
            std::cout << "\nПримеры использования:\n";
            std::cout << "  calculator -o sin 1.57\n";
            std::cout << "  calculator --operation cos --mode degrees 45\n";
            std::cout << "  calculator -o sin -m radians 3.14\n";
            return 0;
        }
		
        po::notify(vm);

    } catch (po::error& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
        std::cerr << desc << std::endl;
        return 1;
    }

    if (operation != "sin" && operation != "cos") {
        std::cerr << "Ошибка: неизвестная операция '" << operation << "'" << std::endl;
        std::cerr << "Допустимые операции: sin, cos" << std::endl;
        return 1;
    }

    if (mode != "radians" && mode != "degrees") {
        std::cerr << "Ошибка: недопустимый режим '" << mode << "'" << std::endl;
        std::cerr << "Допустимые режимы: radians, degrees" << std::endl;
        return 1;
    }

    double result = 0.0;
    double angle = operand;

    try {
        if (mode == "degrees") {
            angle = degreesToRadians(operand);
        }

        if (operation == "sin") {
            result = std::sin(angle);
            std::cout << "sin(" << operand << " " << mode << ") = " << result << std::endl;
        } else if (operation == "cos") {
            result = std::cos(angle);
            std::cout << "cos(" << operand << " " << mode << ") = " << result << std::endl;
        }

    } catch (const std::exception& e) {
        std::cerr << "Ошибка при вычислении: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
