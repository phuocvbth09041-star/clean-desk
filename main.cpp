#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <fstream>
#include <algorithm>
#include <windows.h>
#include <conio.h>

// --- KHAI BÁO CÁC HÀM ---

/**
 * Hàm phân lo?i file d?a trên ph?n m? r?ng.
 * S? d?ng Windows API d? thay th? std::filesystem.
 */
void phanLoaiFile(const std::string& folder) {
    std::cout << "[Info] Dang bat dau phan loai file trong: " << folder << "..." << std::endl;

    std::string searchPath = folder;
    bool endsWithSlash = false;
    if (!searchPath.empty()) {
        char lastChar = searchPath[searchPath.size() - 1];
        if (lastChar == '\\' || lastChar == '/') {
            endsWithSlash = true;
        }
    }

    if (!endsWithSlash) {
        searchPath += "\\";
    }
    searchPath += "*";

    std::string logFileName = "cleandesk_undo.log";
    std::string logPath = folder;
    bool logPathEndsWithSlash = false;
    if (!logPath.empty()) {
        char lastChar = logPath[logPath.size() - 1];
        if (lastChar == '\\' || lastChar == '/') {
            logPathEndsWithSlash = true;
        }
    }
    if (!logPathEndsWithSlash) {
        logPath += "\\";
    }
    logPath += logFileName;

    std::ofstream logFile;
    logFile.open(logPath.c_str(), std::ios::app);

    WIN32_FIND_DATAA findData;
    HANDLE hFind = FindFirstFileA((searchPath.c_str()), &findData);

    if (hFind != INVALID_HANDLE_VALUE) {
        do {
            std::string fileName = findData.cFileName;
            if (fileName == "." || fileName == "..") {
                continue;
            }

            if (!(findData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)) {
                std::string fullPath = folder;
                bool folderEndsWithSlash = false;
                if (!fullPath.empty()) {
                    char lastChar = fullPath[fullPath.size() - 1];
                    if (lastChar == '\\' || lastChar == '/') {
                        folderEndsWithSlash = true;
                    }
                }

                if (fullPath.empty() || folderEndsWithSlash) {
                    fullPath += fileName;
                } else {
                    fullPath += "\\" + fileName;
                }
                
                size_t lastDot = fileName.find_last_of(".");
                std::string ext = (lastDot != std::string::npos) ? fileName.substr(lastDot) : "";
                
                for (size_t i = 0; i < ext.length(); ++i) {
                    ext[i] = (char)std::tolower((unsigned char)ext[i]);
                }

                std::string category;
                if (ext == ".jpg" || ext == ".jpeg" || ext == ".png" || ext == ".webp") category = "Hinh_Anh";
                else if (ext == ".pdf" || ext == ".doc" || ext == ".docx" || ext == ".txt" || ext == ".xlsx") category = "Tai_Lieu";
                else if (ext == ".exe" || ext == ".msi") category = "Bo_Cai_Sat";
                else if (ext == ".zip" || ext == ".rar" || ext == ".7z") category = "File_Nen";
                else if (ext == ".mp4" || ext == ".mkv" || ext == ".avi") category = "Video";
                else category = "Khac";

                std::string targetDir = folder;
                bool targetDirEndsWithSlash = false;
                if (!targetDir.empty()) {
                    char lastChar = targetDir[targetDir.size() - 1];
                    if (lastChar == '\\' || lastChar == '/') {
                        targetDirEndsWithSlash = true;
                    }
                }

                if (targetDir.empty() || targetDirEndsWithSlash) {
                    targetDir += category;
                } else {
                    targetDir += "\\" + category;
                }
                
                CreateDirectoryA(targetDir.c_str(), NULL);

                std::string targetPath = targetDir;
                bool targetPathEndsWithSlash = false;
                if (!targetPath.empty()) {
                    char lastChar = targetPath[targetPath.size() - 1];
                    if (lastChar == '\\' || lastChar == '/') {
                        targetPathEndsWithSlash = true;
                    }
                }

                if (targetPath.empty() || targetPathEndsWithSlash) {
                    targetPath += fileName;
                } else {
                    targetPath += "\\" + fileName;
                }

                if (fullPath != targetPath) {
                    if (MoveFileA(fullPath.c_str(), targetPath.c_str())) {
                        if (logFile.is_open()) {
                            logFile << fullPath << "|" << targetPath << std::endl;
                        }
                    } else {
                        std::cerr << "[Error] Khong the di chuyen: " << fileName << std::endl;
                    }
                }
            }
        } while (FindNextFileA(hFind, &findData) && hFind != INVALID_HANDLE_VALUE);
        FindClose(hFind);
    }

    if (logFile.is_open()) logFile.close();
    std::cout << "[Success] Da phan loai xong." << std::endl;
}

void timVaXoaFileTrung(const std::string& folder) {
    std::cout << "[Info] Dang tim va xoa file trung trong: " << folder << "..." << std::endl;
}

void hoanTac(const std::string& folder) {
    std::cout << "[Info] Dang hoan tac cac thay doi tai: " << folder << "..." << std::endl;

    std::string logPath = folder;
    bool logPathEndsWithSlash = false;
    if (!logPath.empty()) {
        char lastChar = logPath[logPath.size() - 1];
        if (lastChar == '\\' || lastChar == '/') {
            logPathEndsWithSlash = true;
        }
    }
    if (!logPathEndsWithSlash) {
        logPath += "\\";
    }
    logPath += "cleandesk_undo.log";

    std::ifstream logFile;
    logFile.open(logPath.c_str());
    if (!logFile.is_open()) {
        std::cout << "[Info] Khong tim thay file log hoan tac." << std::endl;
        return;
    }

    std::vector<std::pair<std::string, std::string> > undoList;
    std::string line;
    while (std::getline(logFile, line)) {
        size_t pos = line.find('|');
        if (pos != std::string::npos) {
            undoList.push_back(std::make_pair(line.substr(0, pos), line.substr(pos + 1)));
        }
    }
    logFile.close();

    for (int i = (int)undoList.size() - 1; i >= 0; --i) {
        MoveFileA(undoList[i].second.c_str(), undoList[i].first.c_str());
    }

    std::vector<std::string> categories;
    categories.push_back("Hinh_Anh");
    categories.push_back("Tai_Lieu");
    categories.push_back("Bo_Cai_Sat");
    categories.push_back("File_Nen");
    categories.push_back("Video");
    categories.push_back("Khac");

    for (size_t i = 0; i < categories.size(); ++i) {
        std::string targetDir = folder;
        bool targetDirEndsWithSlash = false;
        if (!targetDir.empty()) {
            char lastChar = targetDir[targetDir.size() - 1];
            if (lastChar == '\\' || lastChar == '/') {
                targetDirEndsWithSlash = true;
            }
        }

        if (targetDir.empty() || targetDirEndsWithSlash) {
            targetDir += categories[i];
        } else {
            targetDir += "\\" + categories[i];
        }
        RemoveDirectoryA(targetDir.c_str());
    }

    DeleteFileA(logPath.c_str());
    std::cout << "[Success] Da hoan tac xong." << std::endl;
}

int main() {
    // Cau hinh UTF-8 cho Console Windows
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    int choice = -1;
    std::string folderPath;

    // UI Mau cho chu
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 10); // Mau xanh lam

    std::cout << "========================================" << std::endl;
    std::cout << "          CLEAN DESK APPLICATION         " << std::endl;
    std::cout << "========================================" << std::endl;

    while (choice != 0) {
        SetConsoleTextAttribute(hConsole, 7); // Mau trang mac dinh
        std::cout << "\n--- MENU CHUC NANG ---" << std::endl;
        std::cout << "1. Phan loai file" << std::endl;
        std::cout << "2. Tim va xoa file trung" << std::endl;
        std::cout << "3. Hoan tac" << std::endl;
        std::cout << "0. Thoat" << std::endl;
        std::cout << "-----------------------" << std::endl;
        std::cout << "Lua chon cua ban: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Loi: Vui long nhap mot con so!" << std::endl;
            continue;
        }

        if (choice >= 1 && choice <= 3) {
            std::cout << "Nhap duong dan thu muc (Nhan Enter de dung thu muc hien tai): ";
            std::string input;
            std::cin.ignore(); 
            std::getline(std::cin, input);

            folderPath = input.empty() ? "." : input;

            DWORD attrs = GetFileAttributesA(folderPath.c_str());
            if (attrs != INVALID_FILE_ATTRIBUTES && (attrs & FILE_ATTRIBUTE_DIRECTORY)) {
                switch (choice) {
                    case 1: phanLoaiFile(folderPath); break;
                    case 2: timVaXoaFileTrung(folderPath); break;
                    case 3: hoanTac(folderPath); break;
                }
            } else {
                std::cout << "[Error] Duong dan khong hop le!" << std::endl;
            }
        } else if (choice == 0) {
            std::cout << "Dang thoat chuong trinh... Tam biet!" << std::endl;
        } else {
            std::cout << "[Error] Lua chon khong hop le." << std::endl;
        }

        std::cout << "\nNhan mot phim bat ky de tiep tuc..." << std::endl;
        _getch();
    }

    return 0;
}

