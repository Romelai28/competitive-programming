// Asume pendientes enteras insertadas en orden decreciente
// Responde queries de maximo en un punto
struct CHT{
	struct Line{
		tint m, b;
		tint eval(tint x){ return m*x + b; }
	};
	
	vector<Line> hull;
	
	// m_A > m_B > m_C
	// Obtene f_A(P_AB) = f_B(P_AB)
	// Obtene f_B(P_BC) = f_C(P_BC)
	// B es optimo sii P_BC < P_AB
	bool bad(Line A, Line B, Line C){ // Fijarse que lo que multiplico en ambos lados (m_i - m_j) sea > 0
		return (__int128)(C.b - B.b)*(A.m-B.m) >= (__int128)(B.b-A.b)*(B.m-C.m);
	}
	
	void add(tint m, tint b){
		if (!hull.empty() && hull.back().m == m){
			if (hull.back().b >= b) return ;
			hull.pop_back();
		}
		
		Line C = {m, b};
		while (SIZE(hull) >= 2 && bad(hull[SIZE(hull)-2], hull.back(), C))
			hull.pop_back();
		hull.pb(C);
	}
	
	// Asume queries en orden creciente
	tint query(tint x){
		if (hull.empty()) return NEG_INF; 
		while (SIZE(hull) >= 2 && hull.back().eval(x) <= hull[SIZE(hull)-2].eval(x))
			hull.pop_back();
		return hull.back().eval(x);
	}
	
	// Responde queries en orden arbitrario
	tint queryBS(tint x){
		int l = 0, r = SIZE(hull)-1;
		while (l < r){
			int m = (l+r)/2;
			if (hull[m].eval(x) <= hull[m+1].eval(x)) l = m+1;
			else r = m;
		}
		return hull[l].eval(x);
	}
};

// Si quisieras responder minimo con pendientes decrecientes, necesitas cambiar:
// 1. En la query normal cambiar la condicion por >= y ahora analizar si saco el primer elemento (usar deque)
// 2. En la query BS ahora la condicion es >= 
// 3. En add modificar el if
// 4. En bad invertir el simbolo a <= 