// O(B * M) — في كل i بنعالج كل زوج (u, v) بيختلف في بت i بس: u[i] = 0, v = u | (1 << i)

/*
 * Subset Zeta Transform: F(m) = sum_{s sub m} f(s)
 *
 * ازاي تجيبها:
 * - DP: بعد بت i، dp[m] = مجموع s اللي مسموح تنزل من 1 -> 0 في البتات 0..i بس.
 *   لو m[i] == 0: مفيش خيار. لو m[i] == 1: سيبها 1 (dp[m]) + نزّلها 0 (dp[m ^ (1 << i)]).
 * - على الزوج (u, v): (u', v') = (u, v + u)
 *
 * Applications:
 * - OR convolution: (a | b) sub m <=> a sub m && b sub m
 *   -> forward(A), forward(B), C[m] = A[m] * B[m], backward(C)
 * - Disjoint pairs (x & y == 0): y sub ~x حيث ~x = (M - 1) ^ x (لازم M = 2^B) -> F(~x)
 * - Max على submasks: بدّل += بـ max= (أو احتفظ بـ (mx1, mx2) لتعظيم a[i] + a[j] مع a[i] & a[j] == 0)
 */
// subset contribute to its superset
void forward(vector<int> &dp) {
    for (int i = 0; i < B; ++i)
        for (int m = 0; m < M; ++m)
            if (m & (1 << i))
                dp[m] += dp[m ^ (1 << i)];
}

/*
 * Superset Zeta Transform: G(m) = sum_{s sup m} f(s)
 *
 * ازاي تجيبها:
 * - DP: مسموح لـ s تطلع من 0 -> 1 في البتات 0..i بس.
 *   لو m[i] == 1: مفيش خيار. لو m[i] == 0: سيبها 0 + طلّعها 1 (كل m عنده m[i] == 1 يبعت لـ m ^ (1 << i)).
 * - على الزوج (u, v): (u', v') = (u + v, v)
 * - تشبيه Number Theory: جمع المضاعفات sum_{m | d} f(d)، بس كل prime هنا بت بأس في {0, 1}.
 *
 * Applications:
 * - AND convolution: (a & b) sup m <=> a sup m && b sup m
 *   -> forwardRev(A), forwardRev(B), C[m] = A[m] * B[m], backwardRev(C)
 * - عدد العناصر اللي بتحتوي كل بتات m: شغّلها على freq -> #{x : m sub x}
 * - Subsequences الـ AND بتاعها superset لـ m: c = G(m) -> pow2[c] - 1 (كمّل بـ backwardRev)
 */
// superset contribute to its subset
void forwardRev(vector<int> &dp) {
    for (int i = 0; i < B; ++i)
        for (int m = M - 1; ~m; --m)
            if (m & (1 << i))
                dp[m ^ (1 << i)] += dp[m];
}

/*
 * Subset Mobius Transform (معكوس forward): f(m) = sum_{s sub m} (-1)^|m \ s| * F(s)
 *
 * ازاي تجيبها:
 * - متفكّرش في إشارات inclusion-exclusion؛ اعكس معادلة الزوج في forward:
 *   u_new = u_old,  v_new = v_old + u_old  ==>  v_old = v_new - u_new
 * - ده dp[m] -= dp[m ^ (1 << i)]. تحويلات البتات مستقلة فـ عكس كل بت يعكس الكل.
 *
 * Applications:
 * - تقفيل OR convolution بعد ضرب forward(A) * forward(B).
 * - Subsequences بـ OR == m بالضبط:
 *   forward(freq) -> dp[m] = pow2[dp[m]] - 1 -> backward(dp)
 * - تنبيه: مينفعش تعكس max=/min=، ومع الـ mod ظبّط السالب.
 */
// remove subset contribution from superset
void backward(vector<int> &dp) {
    for (int i = 0; i < B; ++i)
        for (int m = M - 1; ~m; --m)
            if (m & (1 << i))
                dp[m] -= dp[m ^ (1 << i)];
}

/*
 * Superset Mobius Transform (معكوس forwardRev): f(m) = sum_{s sup m} (-1)^|s \ m| * G(s)
 *
 * ازاي تجيبها:
 * - اعكس معادلة الزوج في forwardRev:
 *   u_new = u_old + v_old,  v_new = v_old  ==>  u_old = u_new - v_new
 * - ده dp[m ^ (1 << i)] -= dp[m]. نفس فكرة Mobius inversion على المضاعفات.
 *
 * Applications:
 * - تقفيل AND convolution بعد ضرب forwardRev(A) * forwardRev(B).
 * - Subsequences بـ AND == m بالضبط:
 *   forwardRev(freq) -> dp[m] = pow2[dp[m]] - 1 -> backwardRev(dp)
 * - k-tuples بـ AND == 0:
 *   G = forwardRev(freq) -> G[m] = G[m]^k -> backwardRev(G) -> اقرأ G[0] (أسرع من O(3^B))
 */
// remove superset contribution from subset
void backwardRev(vector<int> &dp) {
    for (int i = 0; i < B; ++i)
        for (int m = 0; m < M; ++m)
            if (m & (1 << i))
                dp[m ^ (1 << i)] -= dp[m];
}

/*
 * Cheat sheet:
 * - OR  conv: forward    -> multiply     -> backward
 * - AND conv: forwardRev -> multiply     -> backwardRev
 * - subseq OR  == m: forward(freq)    -> 2^dp[m] - 1 -> backward
 * - subseq AND == m: forwardRev(freq) -> 2^dp[m] - 1 -> backwardRev
 *
 * Gotchas:
 * 1) اتجاه لوب m (تصاعدي/تنازلي) وترتيب i مش شرط صحة هنا؛ كل (u, v) منفصل في نفس i (عادة من 0/1 knapsack).
 * 2) أي mask وسيط t بيقع في [s, m] (forward) أو [m, s] (forwardRev)، فـ M < 2^B ينفع ساعات،
 *    بس خليك على M = 2^B لو هتعمل complement (M - 1) ^ x أو OR conv (عشان a | b ممكن يعدي max(a)).
 */
