struct Info{ ll x, y, g; };
 
Info exgcd(ll a, ll b){
	if (a == 0) return { 0, 1, b};
	auto [k1, k2, g] = exgcd(b%a, a);
	return {k2-k1*(b/a), k1, g};
}

auto [c_inv, y, _] = exgcd(c, mod);
assert(_ == 1); // Inverso es unico

