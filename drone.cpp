// Project Identifier: 1761414855B69983BD8035097EFBD312EB2517F0
#include <iostream>
#include <vector>
#include <getopt.h>

#include "Vertex.h"
#include "MST.h"
#include "FASTTSP.h"
#include "OPTTSP.h"

using namespace std;

// Enum for the three modes
enum class Mode {
    MST,
    FASTTSP,
    OPTTSP,
    NONE
};

void printHelp() {
    cout << "Usage: drone --mode <MST|FASTTSP|OPTTSP>\n";
    cout << "  -m, --mode    Specify the mode: MST, FASTTSP, or OPTTSP\n";
    cout << "  -h, --help    Print this help message\n";
}

Mode parseCommandLine(int argc, char* argv[]) {
    Mode mode = Mode::NONE;
    
    static struct option long_options[] = {
        {"mode", required_argument, nullptr, 'm'},
        {"help", no_argument, nullptr, 'h'},
        {nullptr, 0, nullptr, 0}
    };

    int opt;
    while ((opt = getopt_long(argc, argv, "m:h", long_options, nullptr)) != -1) {
        switch (opt) {
            case 'm':
                if (string(optarg) == "MST") {
                    mode = Mode::MST;
                } else if (string(optarg) == "FASTTSP") {
                    mode = Mode::FASTTSP;
                } else if (string(optarg) == "OPTTSP") {
                    mode = Mode::OPTTSP;
                } else {
                    cerr << "Error: Invalid mode '" << optarg << "'\n";
                    exit(1);
                }
                break;
            case 'h':
                printHelp();
                exit(0);
            default:
                cerr << "Error: Invalid command line argument\n";
                exit(1);
        }
    }

    if (mode == Mode::NONE) {
        cerr << "Error: Mode must be specified with -m or --mode\n";
        exit(1);
    }
    
    return mode;
}

vector<Vertex> readInput() {
    size_t n;
    cin >> n;
    
    vector<Vertex> vertices;
    vertices.reserve(n);

    for (size_t i = 0; i < n; ++i) {
        int x, y;
        cin >> x >> y;
        vertices.push_back({x, y, classifyZone(x, y)});
    }
    
    return vertices;
}

int main(int argc, char* argv[]) {
    ios_base::sync_with_stdio(false);
    cin.tie(nullptr);

    Mode mode = parseCommandLine(argc, argv);
    vector<Vertex> vertices = readInput();

    switch (mode) {
        case Mode::MST:
            runMST(vertices);
            break;
        case Mode::FASTTSP:
            runFASTTSP(vertices);
            break;
        case Mode::OPTTSP:
            runOPTTSP(vertices);
            break;
        default:
            cerr << "Error: No mode specified\n";
            exit(1);
    }

    return 0;
}