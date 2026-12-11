// g++ ax.cpp -o ax
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <filesystem>
#include <cstdlib>

namespace fs = std::filesystem;

#if defined(_WIN32)
#include <windows.h>
fs::path get_executable_path() {
    char buffer[MAX_PATH];
    DWORD len = GetModuleFileNameA(NULL, buffer, MAX_PATH);
    if (len > 0 && len < MAX_PATH) {
        return fs::path(buffer);
    }
    return fs::path();
}
#elif defined(__linux__)
#include <unistd.h>
fs::path get_executable_path() {
    char buffer[1024];
    ssize_t len = readlink("/proc/self/exe", buffer, sizeof(buffer) - 1);
    if (len != -1) {
        buffer[len] = '\0';
        return fs::path(buffer);
    }
    return fs::path();
}
#elif defined(__APPLE__)
#include <mach-o/dyld.h>
fs::path get_executable_path() {
    char buffer[1024];
    uint32_t size = sizeof(buffer);
    if (_NSGetExecutablePath(buffer, &size) == 0) {
        return fs::path(buffer);
    }
    return fs::path();
}
#else
fs::path get_executable_path() {
    return fs::path();
}
#endif

// Default fallback template in case template.cpp is not found
const std::string DEFAULT_TEMPLATE = R"(// g++ -O2 -std=c++20 {{PROBLEM_NAME}}.cpp -o {{PROBLEM_NAME}}
#pragma GCC optimize("O3,unroll-loops")
#pragma GCC target("avx2,bmi,bmi2,lzcnt,popcnt")

#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define fi first
#define se second
#define likely(x)   __builtin_expect(!!(x), 1)
#define unlikely(x) __builtin_expect(!!(x), 0)

void solve() {
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
)";

std::string replace_all(std::string str, const std::string& from, const std::string& to) {
    if (from.empty()) return str;
    size_t start_pos = 0;
    while ((start_pos = str.find(from, start_pos)) != std::string::npos) {
        str.replace(start_pos, from.length(), to);
        start_pos += to.length();
    }
    return str;
}

std::string get_template_content(const std::string& problem_name) {
    std::vector<fs::path> search_paths;

    // 1. Current working directory (if not the target file itself)
    if (problem_name != "TEMPLATE" && problem_name != "template") {
        search_paths.push_back(fs::current_path() / "template.cpp");
    }

    // 2. Directory where ax executable is located
    fs::path exe_path = get_executable_path();
    if (!exe_path.empty() && exe_path.has_parent_path()) {
        search_paths.push_back(exe_path.parent_path() / "template.cpp");
    }

    // 3. User home directory / config directory
#if defined(_WIN32)
    const char* user_profile = std::getenv("USERPROFILE");
    if (user_profile) {
        search_paths.push_back(fs::path(user_profile) / ".config" / "ax" / "template.cpp");
        search_paths.push_back(fs::path(user_profile) / ".ax" / "template.cpp");
    }
    const char* app_data = std::getenv("APPDATA");
    if (app_data) {
        search_paths.push_back(fs::path(app_data) / "ax" / "template.cpp");
    }
#else
    const char* home = std::getenv("HOME");
    if (home) {
        search_paths.push_back(fs::path(home) / ".config" / "ax" / "template.cpp");
        search_paths.push_back(fs::path(home) / ".ax" / "template.cpp");
    }
#endif

    // Try finding template.cpp in search paths
    for (const auto& path : search_paths) {
        std::error_code ec;
        if (fs::exists(path, ec) && fs::is_regular_file(path, ec)) {
            std::ifstream file(path);
            if (file.is_open()) {
                std::stringstream buffer;
                buffer << file.rdbuf();
                return buffer.str();
            }
        }
    }

    // Fallback to built-in template
    return DEFAULT_TEMPLATE;
}

int main(int argc, char* argv[]) {
    std::string problem_name;

    // Read problem name from command line argument if provided, otherwise prompt
    if (argc > 1) {
        problem_name = argv[1];
    } else {
        std::cout << "Enter problem name (e.g., 111A): ";
        std::cin >> problem_name;
    }

    if (problem_name.empty()) {
        std::cerr << "Error: Problem name cannot be empty.\n";
        return 1;
    }

    // Capitalize letters in the problem name (e.g., 111a -> 111A)
    for (char &c : problem_name) {
        c = std::toupper(static_cast<unsigned char>(c));
    }

    std::string filename = problem_name + ".cpp";

    // Check if the file already exists to prevent accidental overwrites
    std::ifstream check_file(filename);
    if (check_file.is_open()) {
        std::cerr << "Warning: " << filename << " already exists! Aborting to avoid overwrite.\n";
        return 1;
    }

    // Load template and perform substitutions
    std::string template_content = get_template_content(problem_name);
    template_content = replace_all(template_content, "{{PROBLEM_NAME}}", problem_name);
    template_content = replace_all(template_content, "{{PROBLEM}}", problem_name);
    template_content = replace_all(template_content, "{{NAME}}", problem_name);
    template_content = replace_all(template_content, "$PROBLEM_NAME$", problem_name);
    template_content = replace_all(template_content, "$PROBLEM$", problem_name);

    // Write to destination file
    std::ofstream out(filename);
    if (!out) {
        std::cerr << "Error: Could not create file " << filename << "\n";
        return 1;
    }

    out << template_content;
    out.close();

    std::cout << "Successfully created " << filename << "\n";

    return 0;
}