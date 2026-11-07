#include "SpeedTest.h"
#include "StudentGroup.h"
#include "DataGenerator.h"
#include "Timer.h"

namespace {

    void printTime(double t) {
        if (t < 0) cout << setw(12) << "-";
        else       cout << setw(12) << t;
    }

    template <typename Container>
    void testContainer(const string &title, const vector<size_t> &sizes,
                       Method m, const string &dir, size_t slowLimit) {
        using Group = StudentGroup<Container>;

        cout << "\n" << title << "  (split time in seconds)\n"
             << right << setw(10) << "Records" << setw(10) << "Read"
             << setw(12) << "S1 loops" << setw(12) << "S1 algo"
             << setw(12) << "S2 loops" << setw(12) << "S2 algo"
             << setw(10) << "Failed" << setw(10) << "Passed" << "\n"
             << string(88, '-') << "\n";

        for (size_t n : sizes) {
            const string path = DataGenerator::studentsPath(n, dir);
            double readTime = 0, s1Loops = -1, s1Algo = -1, s2Loops = -1, s2Algo = -1;
            size_t failedCount = 0, passedCount = 0;
            bool ok = true;

            try {
                {   // Strategy 1, loops
                    Timer r;
                    Group all;
                    all.load(path);
                    readTime = r.elapsed();

                    Group failed, passed;
                    Timer t;
                    all.splitCopyLoops(m, failed, passed);
                    s1Loops = t.elapsed();
                    failedCount = failed.size();
                    passedCount = passed.size();
                }
                {   // Strategy 1, algorithms
                    Group all;
                    all.load(path);
                    Group failed, passed;
                    Timer t;
                    all.splitCopyAlgo(m, failed, passed);
                    s1Algo = t.elapsed();
                    if (failed.size() != failedCount || passed.size() != passedCount) ok = false;
                }
                if (n <= slowLimit) {   // Strategy 2, loops
                    Group all;
                    all.load(path);
                    Timer t;
                    Group failed = all.splitMoveLoops(m);
                    s2Loops = t.elapsed();
                    if (failed.size() != failedCount || all.size() != passedCount) ok = false;
                }
                {   // Strategy 2, algorithms
                    Group all;
                    all.load(path);
                    Timer t;
                    Group failed = all.splitMoveAlgo(m);
                    s2Algo = t.elapsed();
                    if (failed.size() != failedCount || all.size() != passedCount) ok = false;
                }
            } catch (const std::exception &e) {
                cout << setw(10) << n << "  skipped: " << e.what() << endl;
                continue;
            }

            cout << std::fixed << std::setprecision(4) << setw(10) << n << setw(10) << readTime;
            printTime(s1Loops); printTime(s1Algo); printTime(s2Loops); printTime(s2Algo);
            cout << setw(10) << failedCount << setw(10) << passedCount;
            if (!ok) cout << "  <-- results differ!";
            cout << endl;
        }
    }
}

void SpeedTest::runAll(const vector<size_t> &sizes) const {
    cout << "S1 = Strategy 1 (copy to two new containers)\n"
         << "S2 = Strategy 2 (move failed out, erase them from the base container)\n"
         << "loops = plain loops, algo = <algorithm>\n";

    testContainer<vector<Student>>("VECTOR", sizes, method, dir, SLOW_LIMIT);
    testContainer<list<Student>>  ("LIST",   sizes, method, dir, static_cast<size_t>(-1));
    testContainer<deque<Student>> ("DEQUE",  sizes, method, dir, SLOW_LIMIT);
    cout << endl;
}
