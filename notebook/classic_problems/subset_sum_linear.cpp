vl compress(ll c){
	vl groups;
	ll currentPowerOfTwo = 1;
	
	while (c >= currentPowerOfTwo){
		groups.pb(currentPowerOfTwo);
		c -= currentPowerOfTwo;
		currentPowerOfTwo = currentPowerOfTwo << 1;
	}
	
	// The power of this technique is that I create a set of log(c) elements which for any number in the interval [0, c] exists a subset of groups which is able to sum it
	if (c != 0) groups.pb(c); // I push the remainder which isn't a power of two	
	return groups;
}
 
ll solve(){
	ll n, k; cin >> n >> k;
 
	vl isLeaf(n, true); // If is leaf vertex i
	vl levelSize(n, 0); // Size of level i
	vl depth(n, 0); // Depth of vertex i
	vl parent(n, 0); // Parent of vertex i
	
	levelSize[0] = 1;
	
	forsn(i, 1, n){
		ll v; cin >> v; v--;
		parent[i] = v;
		depth[i] = depth[v] + 1;
		levelSize[depth[i]]++;
		isLeaf[v] = false;
	}
	
	ll maxDepth = INF;
	forn(i, n){ if (isLeaf[i]) maxDepth = min(maxDepth, depth[i]); }
		
	bitset<MAX_N+1> B; // B[j] te dice si puedo sumar j con algun subset de [cnt[0], ..., cnt[mxdep]]
	B[0] = 1; // Se puede sumar 0
	ll obligatoryVertexs = 0;
	forn(i, maxDepth+1) obligatoryVertexs += levelSize[i];
	
	ll cotaInferior = (ll) sqrt(obligatoryVertexs);
	vl weights;
	
	map<ll, ll> freqLightWeights;
	
	forn(i, maxDepth+1){
		if (levelSize[i] >= cotaInferior) weights.pb(levelSize[i]); // Si es un peso pesado, entonces lo agrego ya que se que hay cotaInferior de ellos a lo sumo
		else freqLightWeights[levelSize[i]]++; // Si es un peso liviano, cuento sus repeticiones
	}
	
	for (auto [lightWeight, reps] : freqLightWeights){
		// Ahora necesito comprimir las repeticiones del peso liviano
		vl compressedReps = compress(reps); // Esto me genera a lo sumo log(reps) elementos
		for (ll group : compressedReps) weights.pb(lightWeight*group); 
	}
	
	for (ll weight : weights){
		B = B | (B << weight); // B son todos los pesos que podia sumar (seria ignorar a weight) y (B << weight) simboliza para todos los pesos que podria llegar si les sumo el de este nivel (seria usarlo)
	}
	
	if (obligatoryVertexs <= k || obligatoryVertexs <= n-k) return maxDepth+1; // Si podia pintar todo con un solo label
	forn(i, n+1){
		if(B[i] && obligatoryVertexs-i <= n-k && i <= k) return maxDepth+1;
	}
	
	return maxDepth;
}