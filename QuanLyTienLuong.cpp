#include <iostream>
#include <string>
using namespace std;

class NhanVien
{
protected:
    string HoTen;
    string maNV;
    int namSinh;
    int ngayVL;
    int soNgayCong;
    double luongCB;

public:
    NhanVien()
    {
        HoTen = "";
        maNV = "";
        namSinh = 0;
        ngayVL = 0;
        soNgayCong = 0;
        luongCB = 0;
    }
    NhanVien(string ht, string ma, int ns, int nvl, int nc, double luong)
    {
        HoTen = ht;
        maNV = ma;
        namSinh = ns;
        ngayVL = nvl;
        soNgayCong = nc;
        luongCB = luong;
    }
    NhanVien(const NhanVien &nv)
    {
        HoTen = nv.HoTen;
        maNV = nv.maNV;
        namSinh = nv.namSinh;
        ngayVL = nv.ngayVL;
        soNgayCong = nv.soNgayCong;
        luongCB = nv.luongCB;
    }
    virtual ~NhanVien() {}
    virtual void nhap()
    {
        cin.ignore();
        cout << "Nhap ho ten :";
        getline(cin, HoTen);
        cout << "Nhap ma nhan vien :";
        getline(cin, maNV);
        cout << "Nhap nam sinh :";
        cin >> namSinh;
        cout << "Nhap ngay vao lam :";
        cin >> ngayVL;
        cout << "Nhap so ngay cong :";
        cin >> soNgayCong;
        cout << "Nhap luong co ban :";
        cin >> luongCB;
    }
    virtual void xuat() const
    {
        cout << "\n Ho ten :" << HoTen;
        cout << "\n Ma nhan vien : " << maNV;
        cout << "\n Nam sinh :" << namSinh;
        cout << "\n Ngay vao lam :" << ngayVL;
        cout << "\n So ngay cong :" << soNgayCong;
        cout << "\n Luong :" << luongCB << endl;
    }
    virtual int loai() const = 0;
    virtual double tongLuong() const = 0;
};

class NhanVienVanPhong : virtual public NhanVien
{
protected:
    string phongBan;
    double heSoCV;
    double gioLamThem;

    void nhapRieng()
    {
        cout << "Nhap he so chuc vu: ";
        cin >> heSoCV;
        cout << "Nhap so gio lam them: ";
        cin >> gioLamThem;
        cin.ignore();
        cout << "Nhap phong ban cua nhan vien: ";
        getline(cin, phongBan);
    }
    void xuatRieng() const
    {
        cout << " ---[ Nhan vien van phong ]---" << endl;
        cout << "Phong ban: " << phongBan << " | He so chuc vu: " << heSoCV << " | Gio lam them: " << gioLamThem << endl;
    }

public:
    NhanVienVanPhong()
    {
        phongBan = "";
        heSoCV = 0.0;
        gioLamThem = 0.0;
    }

    NhanVienVanPhong(string ht, string ma, int ns, int nvl, int nc, double luong, string pb, double hs, double gio)
        : NhanVien(ht, ma, ns, nvl, nc, luong), phongBan(pb), heSoCV(hs), gioLamThem(gio) {}

    ~NhanVienVanPhong() {}

    void nhap() override
    {
        NhanVien::nhap();
        NhanVienVanPhong::nhapRieng();
    }

    void xuat() const override
    {
        NhanVien::xuat();
        NhanVienVanPhong::xuatRieng();
    }

    double tongLuong() const
    {
        double temp = (luongCB / 26) * soNgayCong * heSoCV;
        return temp + gioLamThem * 50000;
    }

    friend bool operator==(const string &ma, const NhanVienVanPhong &nv)
    {
        return ma == nv.maNV;
    }

    friend bool operator!=(string ma, const NhanVienVanPhong &nv)
    {
        return ma != nv.phongBan;
    }

    friend bool operator>(const NhanVienVanPhong &nv1, const NhanVienVanPhong &nv2)
    {
        if (nv1.tongLuong() == nv2.tongLuong())
        {
            return nv1.HoTen > nv2.HoTen;
        }
        return nv1.tongLuong() > nv2.tongLuong();
    }

    friend double operator+(double &tongT, const NhanVienVanPhong &nv)
    {
        return tongT + nv.tongLuong();
    }

    int loai() const { return 1; }
};

class NhanVienKyThuat : virtual public NhanVien
{
protected:
    string chuyenNganh;
    int soSP;
    int bacKN;

    void nhapRieng()
    {
        cout << "Nhap so san pham hoan thanh:  ";
        cin >> soSP;
        cout << "Nhap so bac kinh nghiem: ";
        cin >> bacKN;
        cin.ignore();
        cout << "Nhap chuyen nganh: ";
        getline(cin, chuyenNganh);
    }

    void xuatRieng() const
    {
        cout << "---[ Nhan vien ky thuat ]---\n";
        cout << " Chuyen nganh: " << chuyenNganh << " | So san pham hoan thanh: " << soSP << " | Bac kinh nghiem: " << bacKN << endl;
    }

public:
    NhanVienKyThuat()
    {
        chuyenNganh = "";
        soSP = 0;
        bacKN = 0;
    }
    NhanVienKyThuat(string ht, string ma, int ns, int nvl, int nc, double luong, string cn, int sp, int kn)
        : NhanVien(ht, ma, ns, nvl, nc, luong), chuyenNganh(cn), soSP(sp), bacKN(kn) {}

    NhanVienKyThuat(const NhanVienKyThuat &n)
    {
        chuyenNganh = n.chuyenNganh;
        soSP = n.soSP;
        bacKN = n.bacKN;
    }
    ~NhanVienKyThuat() {}
    double tongLuong() const
    {
        double temp = (luongCB / 26) * soNgayCong;
        return temp + soSP * 150000 + bacKN * 500000;
    }
    void nhap() override
    {
        NhanVien::nhap();
        NhanVienKyThuat::nhapRieng();
    }

    void xuat() const override
    {
        NhanVien::xuat();
        NhanVienKyThuat::xuatRieng();
    }

    int loai() const { return 2; }
};

class KySuQuanLy : public NhanVienVanPhong, public NhanVienKyThuat
{
public:
    KySuQuanLy() {}
    KySuQuanLy(string ht, string ma, int ns, int nvl, int nc, double luong, string pb, double hs, double gio, string cn, int sp, int kn)
        : NhanVien(ht, ma, ns, nvl, nc, luong), NhanVienVanPhong(ht, ma, ns, nvl, nc, luong, pb, hs, gio), NhanVienKyThuat(ht, ma, ns, nvl, nc, luong, cn, sp, kn) {}
    KySuQuanLy(KySuQuanLy &b) : NhanVien(b), NhanVienVanPhong(b), NhanVienKyThuat(b) {}
    ~KySuQuanLy() {}

    void nhap() override
    {
        NhanVien::nhap();
        NhanVienVanPhong::nhapRieng();
        NhanVienKyThuat::nhapRieng();
    }
    void xuat() const override
    {
        NhanVien::xuat();
        NhanVienVanPhong::xuatRieng();
        NhanVienKyThuat::xuatRieng();
    }
    double tongLuong() const
    {
        double temp = (luongCB / 26) * soNgayCong * heSoCV;
        return temp + soSP * 100000.0 + 3000000.0;
    }
    int loai() const { return 3; }
};

// Day la phan cau 5
template <class T>
void hoanDoi(T &a, T &b)
{
    T temp = a;
    a = b;
    b = temp;
}
template <class T>
void nhapds(T a[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "---Nhan vien thu " << i + 1 << " ---\n";
        a[i].nhap();
    }
}
template <class T>
void inds(T a[], int &n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "---[" << i + 1 << "]---\n";
        a[i].xuat();
    }
}

template <class T>
int timKiemTheoMa(T a[], int n, const string &ma)
{
    int pos = -1;
    for (int i = 0; i < n; i++)
    {
        if (ma == a[i])
        {
            pos = i;
            break;
        }
    }
    return pos;
}

template <class T>
int demPB(T a[], int n, string pb)
{
    int cnt = 0;
    for (int i = 0; i < n; i++)
    {
        if (pb != a[i])
            cnt++;
    }
    return cnt;
}

template <class T>
void chen(T *&a, int &n, int vitri)
{
    if (vitri < 0 || vitri > n)
    {
        cout << "Vi tri chen khong hop le!\n";
        return;
    }

    T x;
    x.nhap();

    T *moi = new T[n + 1];
    for (int i = 0; i < vitri; i++)
    {
        moi[i] = a[i];
    }
    moi[vitri] = x;
    for (int i = vitri; i < n; i++)
    {
        moi[i + 1] = a[i];
    }

    delete[] a;
    a = moi;
    n++;
}

template <class T>
double tongLuongNV(T a[], int n)
{
    double tong = 0.0;
    for (int i = 0; i < n; i++)
    {
        tong = tong + a[i];
    }
    return tong;
}

template <class T>
void sapXep(T a[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int index = i;
        for (int j = i + 1; j < n; j++)
        {
            if (a[index] > a[j])
            {
                index = j;
            }
        }
        if (index != i)
        {
            hoanDoi(a[index], a[i]);
        }
    }
}

// Cau 6
class PhongNhanSu
{
private:
    NhanVienVanPhong *ds;
    int n;

public:
    PhongNhanSu() : ds(nullptr), n(0) {}
    ~PhongNhanSu()
    {
        delete[] ds;
    }

    PhongNhanSu(const PhongNhanSu &) = delete;
    PhongNhanSu &operator=(const PhongNhanSu &) = delete;

    void nhap()
    {
        cout << "So nhan vien can nhap: ";
        cin >> n;
        if (n < 0)
            n = 0;
        delete[] ds;
        ds = (n > 0) ? new NhanVienVanPhong[n] : nullptr;
        nhapds(ds, n);
    }

    void xuat()
    {
        inds(ds, n);
    }

    void timNV()
    {
        string ma;
        cout << "Nhap ma nhan vien can tim: ";
        getline(cin >> ws, ma);
        int pos = timKiemTheoMa(ds, n, ma);
        if (pos != -1)
        {
            ds[pos].xuat();
        }
        else
        {
            cout << "Khong tim thay nhan vien co ma: " << ma << endl;
        }
    }

    void demNhanVien()
    {
        string t;
        cout << "Nhap phong ban cua nhan vien: ";
        getline(cin >> ws, t);
        cout << "So nhan vien khong thuoc phong ban " << t << " la: " << demPB(ds, n, t) << endl;
    }

    void chenNV()
    {
        int pos;
        cout << "Nhap vi tri can chen: ";
        cin >> pos;
        chen(ds, n, pos);
    }

    void tong()
    {
        cout << "Luong cua toan bo nhan vien la " << tongLuongNV(ds, n) << endl;
    }

    void SapXep()
    {
        sapXep(ds, n);
    }
};

template <class T>
class DanhSach
{
private:
    T *a;
    int soLuong; // so luong phan tu hien co
    int sucChua; // suc chua toi da cua danh sach

    void resize()
    {
        T *moi = new T[sucChua * 2];
        for (int i = 0; i < soLuong; i++)
            moi[i] = a[i];
        delete[] a;
        a = moi;
        sucChua *= 2;
    }

public:
    DanhSach(int sc = 10) : sucChua(sc), soLuong(0)
    {
        a = new T[sucChua];
    }

    DanhSach(const DanhSach &) = delete;
    DanhSach &operator=(const DanhSach &) = delete;

    ~DanhSach()
    {
        xoaHet();
        delete[] a;
    }
    DanhSach(DanhSach<T> &b) : soLuong(b.soLuong)
    {
        a = new T[soLuong];
        for (int i = 0; i < soLuong; i++)
        {
            a[i] = b.a[i];
        }
    }
    void them(T &b)
    {
        if (soLuong == sucChua)
            resize();
        a[soLuong++] = b;
        cout << "Them thanh cong !\n";
    }
    void hienThi() const
    {
        for (int i = 0; i < soLuong; i++)
        {
            a[i]->xuat();
        }
    }

    double tongLuong() const
    {
        double tong = 0.0;
        for (int i = 0; i < soLuong; i++)
        {
            tong += a[i]->tongLuong();
        }
        return tong;
    }

    T luongNhoNhat()
    {
        int min_index = 0;
        for (int i = 1; i < soLuong; i++)
        {
            if (a[min_index]->tongLuong() > a[i]->tongLuong())
            {
                min_index = i;
            }
        }
        return a[min_index];
    }

    int dem(int &l)
    {
        int dem = 0;
        for (int i = 0; i < soLuong; i++)
        {
            if (a[i]->loai() == l)
                dem++;
        }
        return dem;
    }

    double trungBinhLuong(int &l)
    {
        double tong = 0;
        int d = 0;
        for (int i = 0; i < soLuong; i++)
        {
            if (a[i]->loai() == l)
            {
                tong += a[i]->tongLuong();
                d++;
            }
        }
        return (d == 0) ? 0 : tong / d;
    }

    void sapXep()
    {
        for (int i = 0; i < soLuong - 1; i++)
        {
            int min_index = i;
            for (int j = i + 1; j < soLuong; j++)
            {
                if (a[min_index]->tongLuong() < a[i]->tongLuong())
                {
                    min_index = j;
                }
            }
            if (min_index != i)
            {
                hoanDoi(a[i], a[min_index]);
            }
        }
    }

    void xoaHet()
    {
        for (int i = 0; i < soLuong; i++)
        {
            delete a[i];
        }
        soLuong = 0;
    }
};

// cau 8
void menuNhanSu()
{
    PhongNhanSu a;
    int chon;
    do
    {
        cout << "========== MENU PHONG NHAN SU ==========" << endl;
        cout << "1. Nhap danh sach nhan vien van phong" << endl;
        cout << "2. Xuat danh sach nhan vien van phong" << endl;
        cout << "3. Tim nhan vien theo ma" << endl;
        cout << "4. Dem nhan vien khong thuoc phong ban nhap tu ban phim" << endl;
        cout << "5. Chen nhan vien vao vi tri k" << endl;
        cout << "6. Tinh tong luong nhan vien" << endl;
        cout << "7. Sap xep theo luong giam dan (bang luong xep theo ho ten)" << endl;
        cout << "0. Quay lai menu chinh" << endl;
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon)
        {
        case 1:
            a.nhap();
            break;
        case 2:
            a.xuat();
            break;
        case 3:
            a.timNV();
            break;
        case 4:
            cin.ignore();
            a.demNhanVien();
            break;
        case 5:
            a.chenNV();
            break;
        case 6:
            a.tong();
            break;
        case 7:
            a.SapXep();
            cout << "Da sap xep xong!" << endl;
            break;
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!" << endl;
        }
    } while (chon != 0);
}

void menuDS()
{
    DanhSach<NhanVien *> ds;
    NhanVien *nv1 = new NhanVienVanPhong("Nguyen Van An", "NV01", 1995, 2020, 24, 10000000, "Nhan su", 1.2, 5);
    NhanVien *nv2 = new NhanVienVanPhong("Tran Thi Binh", "NV02", 1998, 2021, 26, 10000000, "Ke toan", 1.1, 3);
    NhanVien *nv3 = new NhanVienKyThuat("Le Van Cuong", "NV03", 1994, 2019, 25, 11000000, "Co khi", 12, 3);
    NhanVien *nv4 = new NhanVienKyThuat("Pham Minh Duc", "NV04", 1999, 2022, 22, 11000000, "Dien tu", 8, 2);
    NhanVien *nv5 = new KySuQuanLy("Hoang Thi Hoa", "NV05", 1991, 2018, 26, 15000000, "Ky thuat", 1.5, 4, "Tu dong hoa", 10, 4);
    NhanVien *nv6 = new KySuQuanLy("Do Quang Khai", "NV06", 1992, 2018, 25, 15000000, "San xuat", 1.4, 2, "Co dien tu", 15, 4);

    ds.them(nv1);
    ds.them(nv2);
    ds.them(nv3);
    ds.them(nv4);
    ds.them(nv5);
    ds.them(nv6);

    int chon;
    do
    {
        cout << "========== MENU QUAN LY DANH SACH NHAN VIEN ==========" << endl;
        cout << "1. Them nhan vien (NhanVienVanPhong / NhanVienKyThuat / KySuQuanLy)" << endl;
        cout << "2. Hien thi danh sach" << endl;
        cout << "3. Tinh tong luong cua cac nhan vien" << endl;
        cout << "4. Tim nhan vien co luong nho nhat" << endl;
        cout << "5. Dem so luong nhan vien theo loai (1: VP, 2: KT, 3: KSQL)" << endl;
        cout << "6. Tinh trung binh luong theo loai (1: VP, 2: KT, 3: KSQL)" << endl;
        cout << "7. Sap xep danh sach nhan vien theo luong giam dan" << endl;
        cout << "8. Thoat" << endl;
        cout << "Nhap lua chon: ";
        cin >> chon;

        switch (chon)
        {
        case 1:
        {
            int loaiNV;
            cout << "Chon loai (1: NhanVienVanPhong, 2: NhanVienKyThuat, 3: KySuQuanLy): ";
            cin >> loaiNV;
            NhanVien *nv = nullptr;
            if (loaiNV == 1)
                nv = new NhanVienVanPhong();
            else if (loaiNV == 2)
                nv = new NhanVienKyThuat();
            else if (loaiNV == 3)
                nv = new KySuQuanLy();
            else
            {
                cout << "Loai khong hop le!" << endl;
                break;
            }
            nv->nhap();
            ds.them(nv);
            break;
        }
        case 2:
            ds.hienThi();
            break;
        case 3:
            cout << "Tong luong cua tat ca nhan vien: " << ds.tongLuong() << endl;
            break;
        case 4:
        {
            NhanVien *minNV = ds.luongNhoNhat();
            if (minNV != nullptr)
            {
                cout << "Nhan vien co luong nho nhat:" << endl;
                minNV->xuat();
            }
            break;
        }
        case 5:
        {
            int loaiNV;
            cout << "Nhap loai nhan vien (1: NhanVienVanPhong, 2: NhanVienKyThuat, 3: KySuQuanLy): ";
            cin >> loaiNV;
            cout << "So luong nhan vien loai " << loaiNV << " la: " << ds.dem(loaiNV) << endl;
            break;
        }
        case 6:
        {
            int loaiNV;
            cout << "Nhap loai nhan vien (1: NhanVienVanPhong, 2: NhanVienKyThuat, 3: KySuQuanLy): ";
            cin >> loaiNV;
            cout << "Trung binh luong loai " << loaiNV << " la: " << ds.trungBinhLuong(loaiNV) << endl;
            break;
        }
        case 7:
            ds.sapXep();
            cout << "Da sap xep danh sach giam dan theo luong!" << endl;
            break;
        case 8:
            cout << "Thoat menu quan ly danh sach." << endl;
            break;
        default:
            cout << "Lua chon khong hop le!" << endl;
        }
    } while (chon != 8);
}

int main()
{
    int chon;
    do
    {
        cout << "================ CHUONG TRINH QUAN LY TIEN LUONG ================" << endl;
        cout << "1. Cau 8a - Quan ly Phong Nhan Su" << endl;
        cout << "2. Cau 8b - Quan ly Danh Sach da hinh (3 loai nhan vien)" << endl;
        cout << "0. Thoat chuong trinh" << endl;
        cout << "Chon chuc nang: ";
        cin >> chon;

        switch (chon)
        {
        case 1:
            menuNhanSu();
            break;
        case 2:
            menuDS();
            break;
        case 0:
            cout << "Ket thuc chuong trinh!" << endl;
            break;
        default:
            cout << "Lua chon khong hop le!" << endl;
        }
    } while (chon != 0);

    return 0;
}