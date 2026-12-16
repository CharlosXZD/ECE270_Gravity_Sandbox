Console test programs used for the numbers in REPORT_MATERIALS.md.
They compile the project's own simulation.cpp, body.cpp and physics.cpp (no openFrameworks needed):

  clang++ -std=c++17 -O1 -I../src test_accuracy.cpp ../src/simulation.cpp ../src/body.cpp ../src/physics.cpp -o test_accuracy && ./test_accuracy
  (same line for test_scenarios.cpp and make_csv.cpp)

drift.csv : |dE/E| every 1 yr, Sun+Earth+Jupiter, h=0.01, 100 yr (columns euler, verlet, rk4)
conv.csv  : Earth position error after 1 yr for h = 1/10 ... 1/640 (columns euler, verlet, rk4)
