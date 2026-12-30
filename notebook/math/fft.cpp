using cd = complex<double>;

void fft(vector<cd> & a, bool invert) {
    int n = SIZE(a);
    if (n == 1) return;

    vector<cd> a0(n / 2), a1(n / 2);
    for (int i = 0; 2 * i < n; i++) {
        a0[i] = a[2*i];
        a1[i] = a[2*i+1];
    }
    fft(a0, invert);
    fft(a1, invert);

    double ang = 2 * PI / n * (invert ? -1 : 1);
    cd w(1), wn(cos(ang), sin(ang));
    for (int i = 0; 2 * i < n; i++) {
        a[i] = a0[i] + w * a1[i];
        a[i + n/2] = a0[i] - w * a1[i];
        if (invert) {
            a[i] /= 2;
            a[i + n/2] /= 2;
        }
        w *= wn;
    }
}

vl multiply(vl const& a, vl const& b) {
    vector<cd> fa(all(a)), fb(all(b));
    int n = 1;
    while (n < SIZE(a) + SIZE(b)) n <<= 1;
    fa.resize(n);
    fb.resize(n);

    fft(fa, false);
    fft(fb, false);
    forn(i, n) fa[i] *= fb[i]; // fa aca es la representacion por valores del producto
    fft(fa, true); // Hago la interpolacion para obtener los coeficientes

    vl result(n);
	forn(i, n) result[i] = round(fa[i].real());
    return result;
}