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
        cout << "\n Luong :" << luongCB<<endl;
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
    
    void nhapRieng() { 
    	cout<<"Nhap he so chuc vu: ";cin>>heSoCV; 
		cout<<"Nhap so gio lam them: ";cin>>gioLamThem; 
		cin.ignore(); 
		cout<<"Nhap phong ban cua nhan vien: ";getline(cin, phongBan);  
	} 
	void xuatRieng() const{ 
		cout<<" ---[ Nhan vien van phong ]---"<<endl; 
		cout<<"Phong ban: "<<phongBan<<" | He so chuc vu: "<<heSoCV<<" | Gio lam them: "<<gioLamThem<<endl;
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

    friend bool operator==(const string &ma,const NhanVienVanPhong &nv)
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
    
    void nhapRieng() { 
    	cout<<"Nhap so san pham hoan thanh:  ";cin>>soSP; 
    	cout<<"Nhap so bac kinh nghiem: ";cin>>bacKN; 
    	cin.ignore(); 
    	cout<<"Nhap chuyen nganh: ";getline(cin, chuyenNganh); 
	} 
	
	void xuatRieng() const {  
		cout<<"---[ Nhan vien ky thuat ]---\n";
		cout<<" Chuyen nganh: "<<chuyenNganh<<" | So san pham hoan thanh: "<<soSP<<" | Bac kinh nghiem: "<<bacKN<<endl;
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
    double tongLuong () const 
    {
        double temp = (luongCB / 26) * soNgayCong ;
    	return temp + soSP * 150000 + bacKN * 500000;
	}
    void nhap() override
    {
    	NhanVien :: nhap();
    	NhanVienKyThuat::nhapRieng();
    }

    void xuat() const override
    {
    	NhanVien :: xuat();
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
    double tongLuong() const { 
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
        if (n < 0) n = 0;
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
    while(true) { 
    	cout<<"+-------Menu Phong Nhan Su-------+\n"; 
    	cout<<"|1.Nhan thong tin nhan vien      |\n"; 
    	cout<<"|2.In thong tin nhan vien        |\n"; 
    	cout<<"|3.Tim nhan vien theo ma         |\n"; 
    	cout<<"|4.Dem nhan vien khong phong ban |\n"; 
    	cout<<"|5.Chen nhan vien vao vi tri     |\n"; 
    	cout<<"|6.Sap xep nhan vien giam dan    |\n"; 
		cout<<"|7.Tong tien luong cua nhan vien |\n";  
    	cout<<"|0.Thoat                         |\n"; 
    	cout<<"+--------------------------------+\n"; 
    	cout<<"Nhap lua chon: ";cin>>chon; 
    	
    	if(chon==1) { 
    		a.nhap() ; 
		} 
		else if(chon==2) a.xuat(); 
		else if(chon==3) a.timNV();
		else if(chon==4) a.demNhanVien(); 
		else if(chon==5) a.chenNV(); 
		else if(chon==6) a.SapXep();  
		else if(chon==7) a.tong();
		else if(chon==0) { 
			cout<<"Thoat thanh cong!\n"; 
			break;
		}
    	
	}
}

void menuNhanVien()
{
    DanhSach<NhanVien *> ds; 
    int c; 
    while(true) { 
    	cout<<"+-------Menu Phong Nhan Su-------+\n"; 
    	cout<<"|1.Them nhan vien                |\n"; 
    	cout<<"|2.In thong tin nhan vien        |\n"; 
    	cout<<"|3.Tong tien luong cac nhan vien |\n"; 
    	cout<<"|4.Nhan vien co luong thap nhat  |\n"; 
    	cout<<"|5.Dem nhan vien duoc nhap       |\n"; 
    	cout<<"|6.Trung binh luong cua nhan vien|\n"; 
		cout<<"|7.Sap xep nhan vien giam dan    |\n";  
    	cout<<"|0.Thoat                         |\n"; 
    	cout<<"+--------------------------------+\n"; 
    	cout<<"Nhap lua chon: ";cin>>c;   
    	
    	if(c==1) { 
    		NhanVien *a = nullptr; 
    		int chose; 
    		cout<<"Chon nhan vien van them (1. Nhan vien van phong - 2. Nhan vien ky thuat - 3.Ky su quan ly): ";cin>>chose;  
    		if(chose == 1 ) { 
    			a= new NhanVienVanPhong(); 
			} 
			else if(chose == 2) { 
				a= new NhanVienKyThuat(); 
			} 
			else if(chose == 3 ) { 
				a= new KySuQuanLy();
			}  
			a->nhap();
			ds.them(a);	
		} 
		else if(c==2) { 
			ds.hienThi(); 
		}  
		else if(c==3) {  
			int l;
			cout<<"Nhap loai nhan vien (1. Nhan vien van phong - 2. Nhan vien ky thuat - 3.Ky su quan ly): ";cin>>l;
			cout<<"Trung binh luong cua nhan vien la: "<<ds.trungBinhLuong(l)<<endl;
		} 
		else if(c== 4) { 
			auto x = ds.luongNhoNhat(); 
			x->xuat();
		} 
		else if(c == 5) { 
			int l;
			cout<<"Nhap loai nhan vien (1. Nhan vien van phong - 2. Nhan vien ky thuat - 3.Ky su quan ly): ";cin>>l; 
			cout<<"So nhan vien theo loai da nhap co trong danh sach la: "<<ds.dem(l)<<endl;
		} 
		else if(c==6) { 
			int l;
			cout<<"Nhap loai nhan vien (1. Nhan vien van phong - 2. Nhan vien ky thuat - 3.Ky su quan ly): ";cin>>l;
			cout<<"Trung binh tien luong nhan vien theo loai co trong danh sach la: "<<ds.trungBinhLuong(l)<<endl;
		} 
		else if(c==7) { 
			ds.sapXep();
		} 
		else if(c==0) { 
			cout<<"Da thoat chuong trinh \n"; 
			break;
		}
		
	}
    
}

int main()
{
    int c2; 
	while(true) { 
		cout<<"\n---------Menu quan ly----------\n"; 
		cout<<" 1.Phong nhan su                 \n"; 
		cout<<" 2.Quan ly nhan vien             \n"; 
		cout<<" 0.Thoat                         \n"; 
		cout<<"----------------------------------- \n"; 
		cout<<"Nhap lua chon: ";cin>>c2; 
		if(c2 == 1 ) menuNhanSu(); 
		else if(c2 == 2) menuNhanVien(); 
		else if(c2 == 0) break; 
	} 


    return 0;
}
