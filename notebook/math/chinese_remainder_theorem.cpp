using tint = __int128;
struct dxy{tint d, x, y; };

dxy mcde(tint a, tint b){
	dxy r, t;
	if (b == 0){
		r.d = a;
		r.x = 1;
		r.y = 0;
	} else {
		t = mcde(b, a%b);
		r.d = t.d;
		r.x = t.y;
		r.y = t.x - a/b*t.y;
	}
	
	return r;
}

#define modq(x) (((x)%q + q) % q)
tint tcr(vector<tint> &r, vector<tint> &m){
	tint p = 0, q = 1;
	forn(i, SIZE(r)){
		p = modq(p-r[i]);
		dxy w = mcde(m[i], q);
		if (p % w.d) return -1;
		q = q/w.d*m[i];
		p = modq(r[i] + m[i] * p / w.d * w.x);
	}
	
	return p;
}