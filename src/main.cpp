// Proyeksi Penjualan Produk Viral
// Perpangkatan Naif O(n) vs Perpangkatan Cepat O(log n)
// Output: hasil/laporan.html (web interaktif), hasil/runtime.csv, hasil/proyeksi.csv
#include <bits/stdc++.h>
#include <filesystem>
using namespace std;
using namespace chrono;
namespace fs = std::filesystem;
typedef long double ld;

// ===================== ALGORITMA =====================
// Naif (iteratif): n perkalian -> O(n)
ld powerNaive(ld a, long long n) {
    ld r = 1;
    for (long long i = 0; i < n; i++) r *= a;
    return r;
}
// Cepat (rekursif, exponentiation by squaring): T(n) = T(n/2) + O(1) -> O(log n)
ld powerFast(ld a, long long n) {
    if (n == 0) return 1;
    ld h = powerFast(a, n / 2);
    return (n % 2 == 0) ? h * h : h * h * a;
}

// Rata-rata waktu (mikrodetik); diulang agar terukur
double ukurWaktu(ld (*f)(ld, long long), ld a, long long n) {
    long long reps = min(1000000LL, max(100LL, 5000000LL / (n + 1)));
    volatile ld sink = 0;
    auto t0 = high_resolution_clock::now();
    for (long long i = 0; i < reps; i++) sink = f(a, n);
    auto t1 = high_resolution_clock::now();
    return duration<double, micro>(t1 - t0).count() / reps;
}

// ===================== DATASET =====================
vector<string> splitCSV(const string& s) {
    vector<string> out; string cur; bool q = false;
    for (char c : s) {
        if (c == '"') q = !q;
        else if (c == ',' && !q) { out.push_back(cur); cur.clear(); }
        else if (c != '\r') cur += c;
    }
    out.push_back(cur);
    return out;
}

// Laju pertumbuhan per produk: g = boughtInLastMonth / reviews (dibatasi maks 1).
// Data kosong, non-angka, dan <= 0 dibuang. Maks 'maxSampel' produk.
vector<double> muatLaju(const string& path, int maxSampel) {
    vector<double> g;
    ifstream f(path);
    if (!f) return g;
    string line; getline(f, line);
    if (line.size() >= 3 && (unsigned char)line[0] == 0xEF) line = line.substr(3);  // buang BOM
    auto h = splitCSV(line);
    int iR = -1, iB = -1;
    for (int i = 0; i < (int)h.size(); i++) {
        if (h[i] == "reviews") iR = i;
        if (h[i] == "boughtInLastMonth") iB = i;
    }
    if (iR < 0 || iB < 0) return g;
    while ((int)g.size() < maxSampel && getline(f, line)) {
        auto c = splitCSV(line);
        if ((int)c.size() <= max(iR, iB)) continue;
        if (c[iR].empty() || c[iB].empty()) continue;
        try {
            double rev = stod(c[iR]), b = stod(c[iB]);
            if (rev <= 0 || b <= 0) continue;
            g.push_back(min(1.0, b / rev));
        } catch (...) {}
    }
    return g;
}

string tanya(const string& pesan) {
    printf("%s", pesan.c_str());
    string s; getline(cin, s);
    while (!s.empty() && isspace((unsigned char)s.back())) s.pop_back();
    while (!s.empty() && isspace((unsigned char)s.front())) s.erase(s.begin());
    return s;
}

int main() {
    printf("=== PROYEKSI PENJUALAN PRODUK VIRAL: PERPANGKATAN NAIF vs CEPAT ===\n");
    string path = tanya("Path amazon_products.csv (Enter = lewati, pakai data default): ");
    string sp0 = tanya("Penjualan awal P0 (Enter = 100): ");
    string sT = tanya("Horizon waktu T bulan (Enter = 24): ");

    double P0 = sp0.empty() ? 100 : stod(sp0);
    int T = sT.empty() ? 24 : stoi(sT);
    if (T < 1) T = 1;

    // ---- 1. Laju pertumbuhan dari dataset ----
    double gMean = 0.05, gMedian = 0.05;
    int sampel = 0;
    string sumber = "default";
    if (!path.empty()) {
        vector<double> g = muatLaju(path, 10000);
        if (!g.empty()) {
            sampel = (int)g.size();
            gMean = accumulate(g.begin(), g.end(), 0.0) / g.size();
            sort(g.begin(), g.end());
            gMedian = g.size() % 2 ? g[g.size() / 2] : (g[g.size() / 2 - 1] + g[g.size() / 2]) / 2;
            sumber = "dataset";
        } else {
            printf("Gagal memuat dataset (file tidak ada / kolom 'reviews' dan 'boughtInLastMonth' tidak ditemukan). Memakai r default.\n");
        }
    }
    double r = 1.0 + gMedian;  // faktor pertumbuhan per bulan (median lebih tahan outlier)
    printf("Sumber: %s | sampel: %d | laju rata-rata: %.6f | laju median: %.6f\n", sumber.c_str(), sampel, gMean, gMedian);
    printf("Faktor pertumbuhan r = 1 + median = %.6f\n", r);

    // ---- 2. Proyeksi P(t) = P0 * r^t memakai perpangkatan cepat ----
    fs::create_directories("hasil");
    bool cocok = true;
    {
        ofstream out("hasil/proyeksi.csv");
        out << "t,P_naif,P_cepat\n";
        for (int t = 0; t <= T; t++) {
            ld pn = P0 * powerNaive(r, t), pc = P0 * powerFast(r, t);
            if (fabsl(pn - pc) > 1e-9L * max((ld)1, fabsl(pn))) cocok = false;
            out << t << "," << (double)pn << "," << (double)pc << "\n";
        }
    }
    printf("Uji kebenaran (naif == cepat untuk t=0..%d): %s\n", T, cocok ? "LULUS" : "GAGAL");
    printf("Proyeksi P(%d) = %.4f\n", T, (double)(P0 * powerFast(r, T)));

    // ---- 3. Pengukuran running time ----
    vector<long long> UKURAN = {1, 10, 20, 50, 100, 500, 1000, 2000, 5000, 10000};
    ostringstream rt;
    ofstream csv("hasil/runtime.csv");
    csv << "n,naif_us,cepat_us\n";
    printf("\n%-8s | %-14s | %-14s | %s\n", "n", "naif (us)", "cepat (us)", "rasio");
    for (size_t i = 0; i < UKURAN.size(); i++) {
        long long n = UKURAN[i];
        double tn = ukurWaktu(powerNaive, r, n), tc = ukurWaktu(powerFast, r, n);
        printf("%-8lld | %-14.5f | %-14.5f | %.2fx\n", n, tn, tc, tc > 0 ? tn / tc : 0.0);
        csv << n << "," << tn << "," << tc << "\n";
        char buf[200];
        snprintf(buf, sizeof buf, "%s{\"n\":%lld,\"naif\":%.8g,\"cepat\":%.8g}", i ? "," : "", n, tn, tc);
        rt << buf;
    }
    csv.close();

    // ---- 4. Buat laporan web (HTML) dari template ----
    string tpl;
    for (string p : {"web/template.html", "../web/template.html"}) {
        ifstream f(p);
        if (f) { stringstream ss; ss << f.rdbuf(); tpl = ss.str(); break; }
    }
    if (tpl.empty()) { printf("\nTemplate web/template.html tidak ditemukan. Jalankan dari folder utama repo.\n"); return 1; }
    char head[400];
    snprintf(head, sizeof head,
             "{\"r\":%.8g,\"gMean\":%.8g,\"gMedian\":%.8g,\"sampel\":%d,\"sumber\":\"%s\",\"p0\":%.8g,\"T\":%d,\"runtime\":[",
             r, gMean, gMedian, sampel, sumber.c_str(), P0, T);
    string data = string(head) + rt.str() + "]}";
    size_t pos = tpl.find("__DATA__");
    if (pos != string::npos) tpl.replace(pos, 8, data);
    ofstream("hasil/laporan.html") << tpl;

    printf("\nSelesai. Buka hasil/laporan.html di browser. File lain: hasil/runtime.csv, hasil/proyeksi.csv\n");
    return 0;
}
