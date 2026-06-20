#define NOMINMAX
#define _CRT_SECURE_NO_WARNINGS

#include <algorithm>
#include <conio.h>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <windows.h>

using namespace std;

// ==================== 1. HANG SO GIAO DIEN ====================

const int MAU_THUONG = 7;
const int MAU_TIEU_DE = 11;
const int MAU_CHON = 240;
const int MAU_LOI = 12;
const int MAU_OK = 10;

enum Phim {
    PHIM_KHONG = 0,
    PHIM_ENTER = 13,
    PHIM_ESC = 27,
    PHIM_BACKSPACE = 8,
    PHIM_DELETE = 1000,
    PHIM_LEN,
    PHIM_XUONG,
    PHIM_TRAI,
    PHIM_PHAI,
    PHIM_TRANG_TREN,
    PHIM_TRANG_DUOI,
    PHIM_HOME,
    PHIM_END
};

// ==================== 2. CAU TRUC DU LIEU ====================

struct Ngay {
    int ngay;
    int thang;
    int nam;
};

struct KhiTai {
    char maDonVi[16];
    char maKhiTai[16];
    char tenKhiTai[64];
    Ngay ngayNhap;
    int soLuong;
    char tinhTrang[24];
};

enum KhoaSapXep {
    THEO_MA_KHI_TAI = 1,
    THEO_MA_DON_VI,
    THEO_TEN_KHI_TAI,
    THEO_NGAY_NHAP,
    THEO_SO_LUONG
};

// ==================== 3. TIEN ICH CHUOI VA KIEM TRA ====================

string catKhoangTrangDauCuoi(const string& s) {
    size_t trai = s.find_first_not_of(" \t\r\n");
    if (trai == string::npos) return "";
    size_t phai = s.find_last_not_of(" \t\r\n");
    return s.substr(trai, phai - trai + 1);
}

string gomKhoangTrang(const string& s) {
    string ketQua;
    bool vuaGapKhoangTrang = true;
    for (char c : s) {
        if (isspace(static_cast<unsigned char>(c))) {
            if (!vuaGapKhoangTrang) ketQua.push_back(' ');
            vuaGapKhoangTrang = true;
        } else {
            ketQua.push_back(c);
            vuaGapKhoangTrang = false;
        }
    }
    return catKhoangTrangDauCuoi(ketQua);
}

string chuyenInHoa(string s) {
    for (char& c : s) c = static_cast<char>(toupper(static_cast<unsigned char>(c)));
    return s;
}

string chuyenInThuong(string s) {
    for (char& c : s) c = static_cast<char>(tolower(static_cast<unsigned char>(c)));
    return s;
}

string chuanHoaTen(string s) {
    s = gomKhoangTrang(s);
    bool dauTu = true;
    for (char& c : s) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (isspace(uc) || c == '-' || c == '/') {
            dauTu = true;
        } else {
            c = static_cast<char>(dauTu ? toupper(uc) : tolower(uc));
            dauTu = false;
        }
    }
    return s;
}

void saoChepChuoi(char* dich, int kichThuoc, const string& nguon) {
    strncpy(dich, nguon.c_str(), kichThuoc - 1);
    dich[kichThuoc - 1] = '\0';
}

bool maHopLe(const string& ma) {
    if (ma.size() < 3 || ma.size() > 15) return false;
    for (char c : ma) {
        unsigned char uc = static_cast<unsigned char>(c);
        if (!isalnum(uc) && c != '_' && c != '-') return false;
    }
    return true;
}

bool laNamNhuan(int nam) {
    return (nam % 400 == 0) || (nam % 4 == 0 && nam % 100 != 0);
}

bool ngayHopLe(const Ngay& d) {
    if (d.nam < 1950 || d.nam > 2026) return false;
    if (d.thang < 1 || d.thang > 12) return false;
    int soNgay[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (laNamNhuan(d.nam)) soNgay[2] = 29;
    return d.ngay >= 1 && d.ngay <= soNgay[d.thang];
}

bool tachNgay(const string& chuoi, Ngay& ketQua) {
    stringstream ss(chuoi);
    int ngay, thang, nam;
    char gach1, gach2;
    if (!(ss >> ngay >> gach1 >> thang >> gach2 >> nam)) return false;
    if (gach1 != '/' || gach2 != '/') return false;

    Ngay tam{ngay, thang, nam};
    if (!ngayHopLe(tam)) return false;
    ketQua = tam;
    return true;
}

string dinhDangNgay(const Ngay& d) {
    ostringstream oss;
    oss << setfill('0') << setw(2) << d.ngay << "/"
        << setw(2) << d.thang << "/" << setw(4) << d.nam << setfill(' ');
    return oss.str();
}

string canGiua(const string& s, int doRong) {
    if (static_cast<int>(s.size()) >= doRong) return s.substr(0, doRong);
    int trai = (doRong - static_cast<int>(s.size())) / 2;
    int phai = doRong - static_cast<int>(s.size()) - trai;
    return string(trai, ' ') + s + string(phai, ' ');
}

// ==================== 4. GIAO DIEN CONSOLE ====================

void datMau(int mau) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), mau);
}

void diChuyenConTro(int x, int y) {
    COORD toaDo{static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), toaDo);
}

COORD layViTriConTro() {
    CONSOLE_SCREEN_BUFFER_INFO thongTin;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &thongTin);
    return thongTin.dwCursorPosition;
}

void hienConTro(bool hienThi) {
    HANDLE manHinh = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO thongTin;
    GetConsoleCursorInfo(manHinh, &thongTin);
    thongTin.bVisible = hienThi;
    SetConsoleCursorInfo(manHinh, &thongTin);
}

void xoaManHinh() {
    system("cls");
}

int docPhim() {
    int maPhim = _getch();
    if (maPhim == PHIM_ENTER) return PHIM_ENTER;
    if (maPhim == PHIM_ESC) return PHIM_ESC;
    if (maPhim == PHIM_BACKSPACE) return PHIM_BACKSPACE;

    if (maPhim == 0 || maPhim == 224) {
        int maMoRong = _getch();
        switch (maMoRong) {
            case 72: return PHIM_LEN;
            case 80: return PHIM_XUONG;
            case 75: return PHIM_TRAI;
            case 77: return PHIM_PHAI;
            case 73: return PHIM_TRANG_TREN;
            case 81: return PHIM_TRANG_DUOI;
            case 71: return PHIM_HOME;
            case 79: return PHIM_END;
            case 83: return PHIM_DELETE;
            default: return PHIM_KHONG;
        }
    }
    return maPhim;
}

void tamDung() {
    datMau(MAU_THUONG);
    cout << "\nNhan phim bat ky de tiep tuc...";
    _getch();
}

void inThongBao(const string& thongBao, int mau) {
    datMau(mau);
    cout << thongBao << "\n";
    datMau(MAU_THUONG);
}

string nhapHopNhap(const string& nhan, int doRong, const string& giaTriBanDau = "") {
    datMau(MAU_THUONG);
    cout << nhan << "\n";

    COORD viTri = layViTriConTro();
    int x = 4;
    int y = viTri.Y;
    string giaTri = giaTriBanDau;
    int conTro = static_cast<int>(giaTri.size());
    int dauKhung = 0;
    hienConTro(true);

    while (true) {
        if (conTro < dauKhung) dauKhung = conTro;
        if (conTro >= dauKhung + doRong) dauKhung = conTro - doRong + 1;

        string dangHien = giaTri.substr(dauKhung, doRong);
        diChuyenConTro(x, y);
        datMau(MAU_TIEU_DE);
        cout << "[";
        datMau(MAU_THUONG);
        cout << left << setw(doRong) << dangHien;
        datMau(MAU_TIEU_DE);
        cout << "]";
        datMau(MAU_THUONG);
        diChuyenConTro(x + 1 + conTro - dauKhung, y);

        int phim = docPhim();
        if (phim == PHIM_ENTER) {
            hienConTro(false);
            cout << "\n";
            return catKhoangTrangDauCuoi(giaTri);
        }
        if (phim == PHIM_ESC) {
            hienConTro(false);
            cout << "\n";
            return giaTriBanDau;
        }
        if (phim == PHIM_TRAI && conTro > 0) --conTro;
        else if (phim == PHIM_PHAI && conTro < static_cast<int>(giaTri.size())) ++conTro;
        else if (phim == PHIM_HOME) conTro = 0;
        else if (phim == PHIM_END) conTro = static_cast<int>(giaTri.size());
        else if (phim == PHIM_BACKSPACE && conTro > 0) {
            giaTri.erase(conTro - 1, 1);
            --conTro;
        } else if (phim == PHIM_DELETE && conTro < static_cast<int>(giaTri.size())) {
            giaTri.erase(conTro, 1);
        } else if (phim >= 32 && phim <= 255 && static_cast<int>(giaTri.size()) < 120) {
            giaTri.insert(giaTri.begin() + conTro, static_cast<char>(phim));
            ++conTro;
        }
    }
}

int menuMuiTen(const string& tieuDe, const vector<string>& mucChon, const string& huongDan = "") {
    int dongChon = 0;
    hienConTro(false);

    while (true) {
        xoaManHinh();
        datMau(MAU_TIEU_DE);
        cout << "========== " << tieuDe << " ==========\n\n";
        datMau(MAU_THUONG);

        for (int i = 0; i < static_cast<int>(mucChon.size()); ++i) {
            if (i == dongChon) {
                datMau(MAU_CHON);
                cout << "  > " << left << setw(55) << mucChon[i] << " \n";
                datMau(MAU_THUONG);
            } else {
                cout << "    " << mucChon[i] << "\n";
            }
        }

        datMau(8);
        cout << "\nMui ten len/xuong: di chuyen | Enter: chon | Esc: quay lai";
        if (!huongDan.empty()) cout << "\n" << huongDan;
        cout << "\n";
        datMau(MAU_THUONG);

        int phim = docPhim();
        if (phim == PHIM_LEN) dongChon = (dongChon - 1 + static_cast<int>(mucChon.size())) % static_cast<int>(mucChon.size());
        else if (phim == PHIM_XUONG) dongChon = (dongChon + 1) % static_cast<int>(mucChon.size());
        else if (phim == PHIM_ENTER) return dongChon;
        else if (phim == PHIM_ESC) return -1;
    }
}

// ==================== 5. DOC/GHI FILE CO CAU TRUC ====================

bool docTep(vector<KhiTai>& ds, const string& tenTep) {
    ifstream tepDoc(tenTep, ios::binary);
    if (!tepDoc) return false;

    unsigned int soLuong = 0;
    tepDoc.read(reinterpret_cast<char*>(&soLuong), sizeof(soLuong));
    if (!tepDoc) return false;

    vector<KhiTai> tam;
    for (unsigned int i = 0; i < soLuong; ++i) {
        KhiTai kt{};
        tepDoc.read(reinterpret_cast<char*>(&kt), sizeof(KhiTai));
        if (!tepDoc) return false;
        tam.push_back(kt);
    }

    ds = tam;
    return true;
}

bool ghiTep(const vector<KhiTai>& ds, const string& tenTep) {
    ofstream tepGhi(tenTep, ios::binary);
    if (!tepGhi) return false;

    unsigned int soLuong = static_cast<unsigned int>(ds.size());
    tepGhi.write(reinterpret_cast<const char*>(&soLuong), sizeof(soLuong));
    for (const KhiTai& kt : ds) {
        tepGhi.write(reinterpret_cast<const char*>(&kt), sizeof(KhiTai));
    }
    return true;
}

// ==================== 6. NHAP VA XUAT DU LIEU ====================

KhiTai taoKhiTai(const string& maDonVi,
                 const string& maKhiTai,
                 const string& tenKhiTai,
                 const Ngay& ngayNhap,
                 int soLuong,
                 const string& tinhTrang) {
    KhiTai kt{};
    saoChepChuoi(kt.maDonVi, sizeof(kt.maDonVi), maDonVi);
    saoChepChuoi(kt.maKhiTai, sizeof(kt.maKhiTai), maKhiTai);
    saoChepChuoi(kt.tenKhiTai, sizeof(kt.tenKhiTai), tenKhiTai);
    kt.ngayNhap = ngayNhap;
    kt.soLuong = soLuong;
    saoChepChuoi(kt.tinhTrang, sizeof(kt.tinhTrang), tinhTrang);
    return kt;
}

int nhapSoNguyenDuong(const string& nhan, int giaTriMacDinh = 1) {
    while (true) {
        string chuoi = nhapHopNhap(nhan, 12, to_string(giaTriMacDinh));
        stringstream ss(chuoi);
        int so = 0;
        if (ss >> so && so > 0) return so;
        inThongBao("Gia tri phai la so nguyen duong.", MAU_LOI);
    }
}

string chonTinhTrang() {
    vector<string> mucChon = {
        "Cap 1 - Tot",
        "Cap 2 - Kha",
        "Cap 3 - Can bao duong",
        "Hong nhe",
        "Dang sua chua"
    };
    int luaChon = menuMuiTen("CHON TINH TRANG KHI TAI", mucChon, "Menu con xo doc theo yeu cau muc A.");
    if (luaChon < 0) return "Cap 1 - Tot";
    return mucChon[luaChon];
}

int chonHoSoKhiTai(const vector<KhiTai>& ds, const string& tieuDe) {
    if (ds.empty()) {
        xoaManHinh();
        inThongBao("Danh sach dang rong.", MAU_LOI);
        tamDung();
        return -1;
    }

    vector<string> mucChon;
    for (int i = 0; i < static_cast<int>(ds.size()); ++i) {
        ostringstream dong;
        dong << setw(2) << i + 1 << ". "
             << left << setw(10) << ds[i].maKhiTai
             << " | " << left << setw(28) << string(ds[i].tenKhiTai).substr(0, 28)
             << " | SL: " << ds[i].soLuong;
        mucChon.push_back(dong.str());
    }

    return menuMuiTen(tieuDe, mucChon, "Chon mot ho so de thao tac.");
}

void themKhiTai(vector<KhiTai>& ds, const string& tenTep) {
    xoaManHinh();
    datMau(MAU_TIEU_DE);
    cout << "========== M1. THEM MOI HO SO KHI TAI ==========\n\n";
    datMau(MAU_THUONG);
    cout << "Hop textbox cho phep sua bang trai/phai, Backspace, Delete.\n\n";

    string maDonVi;
    while (true) {
        maDonVi = chuyenInHoa(nhapHopNhap("Ma don vi:", 20, "DV01"));
        if (maHopLe(maDonVi)) break;
        inThongBao("Ma don vi khong hop le. Vi du: DV01, C1_D1.", MAU_LOI);
    }

    string maKhiTai;
    while (true) {
        maKhiTai = chuyenInHoa(nhapHopNhap("Ma khi tai:", 20, "VT_01"));
        if (maHopLe(maKhiTai)) break;
        inThongBao("Ma khi tai khong hop le. Chi dung chu, so, dau _ hoac -.", MAU_LOI);
    }

    string tenKhiTai = chuanHoaTen(nhapHopNhap("Ten khi tai:", 45, "Dai vo tuyen dien"));

    Ngay ngayNhap{};
    while (true) {
        string chuoiNgay = nhapHopNhap("Ngay nhap (dd/mm/yyyy):", 14, "01/01/2026");
        if (tachNgay(chuoiNgay, ngayNhap)) break;
        inThongBao("Ngay khong hop le. Hay nhap dung dang dd/mm/yyyy.", MAU_LOI);
    }

    int soLuong = nhapSoNguyenDuong("So luong:", 1);
    string tinhTrang = chonTinhTrang();

    ds.push_back(taoKhiTai(maDonVi, maKhiTai, tenKhiTai, ngayNhap, soLuong, tinhTrang));

    xoaManHinh();
    if (ghiTep(ds, tenTep)) {
        inThongBao("Da them ho so va ghi vao file: " + tenTep, MAU_OK);
    } else {
        inThongBao("Da them ho so vao bo nho, nhung ghi file that bai.", MAU_LOI);
    }
    tamDung();
}

void suaKhiTai(vector<KhiTai>& ds, const string& tenTep) {
    int viTri = chonHoSoKhiTai(ds, "M1. SUA HO SO KHI TAI");
    if (viTri < 0) return;

    KhiTai& kt = ds[viTri];

    xoaManHinh();
    datMau(MAU_TIEU_DE);
    cout << "========== SUA HO SO KHI TAI ==========\n\n";
    datMau(MAU_THUONG);
    cout << "Nhan Enter de giu gia tri cu neu khong muon doi.\n\n";

    string maDonVi;
    while (true) {
        maDonVi = chuyenInHoa(nhapHopNhap("Ma don vi:", 20, kt.maDonVi));
        if (maHopLe(maDonVi)) break;
        inThongBao("Ma don vi khong hop le.", MAU_LOI);
    }

    string maKhiTai;
    while (true) {
        maKhiTai = chuyenInHoa(nhapHopNhap("Ma khi tai:", 20, kt.maKhiTai));
        if (maHopLe(maKhiTai)) break;
        inThongBao("Ma khi tai khong hop le.", MAU_LOI);
    }

    string tenKhiTai = chuanHoaTen(nhapHopNhap("Ten khi tai:", 45, kt.tenKhiTai));

    Ngay ngayNhap{};
    while (true) {
        string chuoiNgay = nhapHopNhap("Ngay nhap (dd/mm/yyyy):", 14, dinhDangNgay(kt.ngayNhap));
        if (tachNgay(chuoiNgay, ngayNhap)) break;
        inThongBao("Ngay khong hop le. Hay nhap dung dang dd/mm/yyyy.", MAU_LOI);
    }

    int soLuong = nhapSoNguyenDuong("So luong:", kt.soLuong);
    string tinhTrang = chonTinhTrang();

    kt = taoKhiTai(maDonVi, maKhiTai, tenKhiTai, ngayNhap, soLuong, tinhTrang);

    xoaManHinh();
    if (ghiTep(ds, tenTep)) {
        inThongBao("Da sua ho so va ghi lai file: " + tenTep, MAU_OK);
    } else {
        inThongBao("Da sua ho so trong bo nho, nhung ghi file that bai.", MAU_LOI);
    }
    tamDung();
}

bool xacNhanCoKhong(const string& cauHoi) {
    vector<string> mucChon = {
        "Co",
        "Khong"
    };
    int luaChon = menuMuiTen("XAC NHAN", mucChon, cauHoi);
    return luaChon == 0;
}

void xoaKhiTai(vector<KhiTai>& ds, const string& tenTep) {
    int viTri = chonHoSoKhiTai(ds, "M1. XOA HO SO KHI TAI");
    if (viTri < 0) return;

    string maCanXoa = ds[viTri].maKhiTai;
    string tenCanXoa = ds[viTri].tenKhiTai;
    if (!xacNhanCoKhong("Ban co chac muon xoa: " + maCanXoa + " - " + tenCanXoa + "?")) return;

    ds.erase(ds.begin() + viTri);

    xoaManHinh();
    if (ghiTep(ds, tenTep)) {
        inThongBao("Da xoa ho so va ghi lai file: " + tenTep, MAU_OK);
    } else {
        inThongBao("Da xoa ho so trong bo nho, nhung ghi file that bai.", MAU_LOI);
    }
    tamDung();
}

void capNhatHoSo(vector<KhiTai>& ds, const string& tenTep) {
    while (true) {
        vector<string> mucChon = {
            "Them moi ho so khi tai",
            "Sua ho so khi tai",
            "Xoa ho so khi tai",
            "Quay lai menu chinh"
        };

        int luaChon = menuMuiTen("M1. CAP NHAT HO SO KHI TAI", mucChon, "Menu con xo doc: them, sua, xoa.");
        if (luaChon == -1 || luaChon == 3) return;

        switch (luaChon) {
            case 0:
                themKhiTai(ds, tenTep);
                break;
            case 1:
                suaKhiTai(ds, tenTep);
                break;
            case 2:
                xoaKhiTai(ds, tenTep);
                break;
        }
    }
}

void inTieuDeBang() {
    cout << "+-----+------------+------------+------------------------------+------------+----------+----------------------+\n";
    cout << "| STT | " << canGiua("Ma DV", 10)
         << " | " << canGiua("Ma KT", 10)
         << " | " << left << setw(28) << "Ten khi tai"
         << " | " << canGiua("Ngay nhap", 10)
         << " | " << canGiua("So luong", 8)
         << " | " << left << setw(20) << "Tinh trang" << " |\n";
    cout << "+-----+------------+------------+------------------------------+------------+----------+----------------------+\n";
}

void inDongBang(const KhiTai& kt, int stt, bool dangChon) {
    if (dangChon) datMau(MAU_CHON);
    cout << "| " << right << setw(3) << stt << " "
         << "| " << canGiua(kt.maDonVi, 10)
         << " | " << canGiua(kt.maKhiTai, 10)
         << " | " << left << setw(28) << string(kt.tenKhiTai).substr(0, 28)
         << " | " << canGiua(dinhDangNgay(kt.ngayNhap), 10)
         << " | " << right << setw(8) << kt.soLuong
         << " | " << left << setw(20) << string(kt.tinhTrang).substr(0, 20)
         << " |\n";
    if (dangChon) datMau(MAU_THUONG);
}

void xemDanhSach(const vector<KhiTai>& ds, const string& tieuDe = "M2. IN DANH SACH KHI TAI") {
    if (ds.empty()) {
        xoaManHinh();
        inThongBao("Danh sach dang rong.", MAU_LOI);
        tamDung();
        return;
    }

    const int soDongMoiTrang = 10;
    int dongDangChon = 0;

    while (true) {
        int trang = dongDangChon / soDongMoiTrang;
        int batDau = trang * soDongMoiTrang;
        int ketThuc = min(batDau + soDongMoiTrang, static_cast<int>(ds.size()));
        int tongTrang = (static_cast<int>(ds.size()) + soDongMoiTrang - 1) / soDongMoiTrang;

        xoaManHinh();
        datMau(MAU_TIEU_DE);
        cout << "========== " << tieuDe << " ==========\n";
        datMau(MAU_THUONG);
        cout << "Len/xuong: di chuyen | PgUp/PgDn: lat trang | Home/End | Esc: quay lai\n";
        cout << "Trang " << trang + 1 << "/" << tongTrang << " - Tong so ho so: " << ds.size() << "\n\n";

        inTieuDeBang();
        for (int i = batDau; i < ketThuc; ++i) {
            inDongBang(ds[i], i + 1, i == dongDangChon);
        }
        cout << "+-----+------------+------------+------------------------------+------------+----------+----------------------+\n";

        int phim = docPhim();
        if (phim == PHIM_ESC || phim == PHIM_ENTER) return;
        if (phim == PHIM_LEN && dongDangChon > 0) --dongDangChon;
        else if (phim == PHIM_XUONG && dongDangChon + 1 < static_cast<int>(ds.size())) ++dongDangChon;
        else if (phim == PHIM_TRANG_TREN) dongDangChon = max(0, dongDangChon - soDongMoiTrang);
        else if (phim == PHIM_TRANG_DUOI) dongDangChon = min(static_cast<int>(ds.size()) - 1, dongDangChon + soDongMoiTrang);
        else if (phim == PHIM_HOME) dongDangChon = 0;
        else if (phim == PHIM_END) dongDangChon = static_cast<int>(ds.size()) - 1;
    }
}

// ==================== 7. SAP XEP ====================

int soSanhNgay(const Ngay& a, const Ngay& b) {
    if (a.nam != b.nam) return a.nam < b.nam ? -1 : 1;
    if (a.thang != b.thang) return a.thang < b.thang ? -1 : 1;
    if (a.ngay != b.ngay) return a.ngay < b.ngay ? -1 : 1;
    return 0;
}

int soSanh(const KhiTai& a, const KhiTai& b, int khoa) {
    int kq = 0;
    switch (khoa) {
        case THEO_MA_KHI_TAI:
            kq = string(a.maKhiTai).compare(b.maKhiTai);
            break;
        case THEO_MA_DON_VI:
            kq = string(a.maDonVi).compare(b.maDonVi);
            break;
        case THEO_TEN_KHI_TAI:
            kq = chuyenInThuong(a.tenKhiTai).compare(chuyenInThuong(b.tenKhiTai));
            break;
        case THEO_NGAY_NHAP:
            kq = soSanhNgay(a.ngayNhap, b.ngayNhap);
            break;
        case THEO_SO_LUONG:
            if (a.soLuong < b.soLuong) kq = -1;
            else if (a.soLuong > b.soLuong) kq = 1;
            else kq = 0;
            break;
    }
    if (kq == 0) kq = string(a.maKhiTai).compare(b.maKhiTai);
    return kq;
}

void sapXepChon(vector<KhiTai>& ds, int khoa) {
    for (int i = 0; i < static_cast<int>(ds.size()) - 1; ++i) {
        int viTriNhoNhat = i;
        for (int j = i + 1; j < static_cast<int>(ds.size()); ++j) {
            if (soSanh(ds[j], ds[viTriNhoNhat], khoa) < 0) viTriNhoNhat = j;
        }
        swap(ds[i], ds[viTriNhoNhat]);
    }
}

void sapXepChen(vector<KhiTai>& ds, int khoa) {
    for (int i = 1; i < static_cast<int>(ds.size()); ++i) {
        KhiTai x = ds[i];
        int j = i - 1;
        while (j >= 0 && soSanh(ds[j], x, khoa) > 0) {
            ds[j + 1] = ds[j];
            --j;
        }
        ds[j + 1] = x;
    }
}

void sapXepNoiBot(vector<KhiTai>& ds, int khoa) {
    for (int i = 0; i < static_cast<int>(ds.size()) - 1; ++i) {
        bool daDoiCho = false;
        for (int j = 0; j < static_cast<int>(ds.size()) - 1 - i; ++j) {
            if (soSanh(ds[j], ds[j + 1], khoa) > 0) {
                swap(ds[j], ds[j + 1]);
                daDoiCho = true;
            }
        }
        if (!daDoiCho) break;
    }
}

int phanHoachNhanh(vector<KhiTai>& ds, int trai, int phai, int khoa) {
    KhiTai chot = ds[phai];
    int i = trai - 1;
    for (int j = trai; j < phai; ++j) {
        if (soSanh(ds[j], chot, khoa) <= 0) {
            ++i;
            swap(ds[i], ds[j]);
        }
    }
    swap(ds[i + 1], ds[phai]);
    return i + 1;
}

void sapXepNhanh(vector<KhiTai>& ds, int trai, int phai, int khoa) {
    if (trai >= phai) return;
    int viTriChot = phanHoachNhanh(ds, trai, phai, khoa);
    sapXepNhanh(ds, trai, viTriChot - 1, khoa);
    sapXepNhanh(ds, viTriChot + 1, phai, khoa);
}

void sapXep(vector<KhiTai>& ds, const string& tenTep) {
    if (ds.empty()) {
        xoaManHinh();
        inThongBao("Danh sach dang rong, khong co du lieu de sap xep.", MAU_LOI);
        tamDung();
        return;
    }

    vector<string> thuatToan = {
        "Sap xep chon",
        "Sap xep chen",
        "Sap xep noi bot",
        "Sap xep nhanh - Quicksort"
    };
    int luaChonThuatToan = menuMuiTen("M3. CHON THUAT TOAN SAP XEP", thuatToan);
    if (luaChonThuatToan < 0) return;

    vector<string> khoa = {
        "Ma khi tai",
        "Ma don vi",
        "Ten khi tai",
        "Ngay nhap",
        "So luong"
    };
    int luaChonKhoa = menuMuiTen("M3. CHON KHOA SAP XEP", khoa, "Day la menu con xo doc.");
    if (luaChonKhoa < 0) return;

    int maKhoa = luaChonKhoa + 1;
    if (luaChonThuatToan == 0) sapXepChon(ds, maKhoa);
    else if (luaChonThuatToan == 1) sapXepChen(ds, maKhoa);
    else if (luaChonThuatToan == 2) sapXepNoiBot(ds, maKhoa);
    else sapXepNhanh(ds, 0, static_cast<int>(ds.size()) - 1, maKhoa);

    ghiTep(ds, tenTep);
    xemDanhSach(ds, "DANH SACH SAU KHI SAP XEP");
}

// ==================== 8. TIM KIEM VA THONG KE ====================

void timKiem(const vector<KhiTai>& ds) {
    if (ds.empty()) {
        xoaManHinh();
        inThongBao("Danh sach dang rong.", MAU_LOI);
        tamDung();
        return;
    }

    string tuKhoa = chuyenInThuong(nhapHopNhap("Nhap tu khoa tim kiem:", 40));
    vector<KhiTai> ketQua;

    for (const KhiTai& kt : ds) {
        string gop = string(kt.maDonVi) + " " + kt.maKhiTai + " " + kt.tenKhiTai + " " + kt.tinhTrang;
        if (chuyenInThuong(gop).find(tuKhoa) != string::npos) {
            ketQua.push_back(kt);
        }
    }

    xemDanhSach(ketQua, "M4. KET QUA TIM KIEM");
}

void thongKe(const vector<KhiTai>& ds) {
    xoaManHinh();
    datMau(MAU_TIEU_DE);
    cout << "========== M5. THONG KE KHI TAI ==========\n\n";
    datMau(MAU_THUONG);

    if (ds.empty()) {
        inThongBao("Danh sach dang rong.", MAU_LOI);
        tamDung();
        return;
    }

    int tongSoLuong = 0;
    map<string, int> theoDonVi;
    map<string, int> theoTinhTrang;

    for (const KhiTai& kt : ds) {
        tongSoLuong += kt.soLuong;
        theoDonVi[kt.maDonVi] += kt.soLuong;
        theoTinhTrang[kt.tinhTrang] += kt.soLuong;
    }

    cout << "Tong so ho so: " << ds.size() << "\n";
    cout << "Tong so luong khi tai: " << tongSoLuong << "\n\n";

    cout << "Thong ke theo don vi:\n";
    for (const auto& muc : theoDonVi) {
        cout << "  " << left << setw(16) << muc.first << ": " << muc.second << "\n";
    }

    cout << "\nThong ke theo tinh trang:\n";
    for (const auto& muc : theoTinhTrang) {
        cout << "  " << left << setw(22) << muc.first << ": " << muc.second << "\n";
    }

    tamDung();
}

// ==================== 9. CHUONG TRINH CHINH ====================

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    hienConTro(false);

    vector<KhiTai> danhSach;

    xoaManHinh();
    datMau(MAU_TIEU_DE);
    cout << "DU AN: QUAN LY TRANG BI KHI TAI THONG TIN cPPK\n\n";
    datMau(MAU_THUONG);
    string tenTep = nhapHopNhap("Nhap ten file du lieu:", 40, "khitai.dat");
    if (tenTep.empty()) tenTep = "khitai.dat";

    if (docTep(danhSach, tenTep)) {
        inThongBao("Da doc du lieu tu file: " + tenTep, MAU_OK);
    } else {
        inThongBao("Chua co file du lieu. Chuong trinh se tao file khi ban them ho so.", MAU_LOI);
    }
    tamDung();

    while (true) {
        vector<string> mucChon = {
            "M1. Cap nhat ho so khi tai",
            "M2. In danh sach khi tai",
            "M3. Sap xep",
            "M4. Tim kiem",
            "M5. Thong ke",
            "M6. Thoat"
        };

        int luaChon = menuMuiTen("QUAN LY TRANG BI KHI TAI THONG TIN cPPK - MUC A",
                                 mucChon,
                                 "File du lieu hien tai: " + tenTep);

        if (luaChon == -1) luaChon = 5;

        switch (luaChon) {
            case 0:
                capNhatHoSo(danhSach, tenTep);
                break;
            case 1:
                xemDanhSach(danhSach);
                break;
            case 2:
                sapXep(danhSach, tenTep);
                break;
            case 3:
                timKiem(danhSach);
                break;
            case 4:
                thongKe(danhSach);
                break;
            case 5:
                ghiTep(danhSach, tenTep);
                xoaManHinh();
                datMau(MAU_OK);
                cout << "Da luu du lieu vao file: " << tenTep << "\n";
                cout << "Ket thuc chuong trinh.\n";
                datMau(MAU_THUONG);
                hienConTro(true);
                return 0;
        }
    }
}
