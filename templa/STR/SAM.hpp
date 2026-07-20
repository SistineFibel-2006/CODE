struct SAM { // 0 - based
  v<I> pa, len, siz, isend, pos;
  v<array<int, 26>> ch;
  I idx = 0, pre = 0;
  SAM(string s) {
    ch.resize(2 * sz(s) + 10);
    pa.resize(2 * sz(s)  + 10);
    len.resize(2 * sz(s)  + 10);
    siz.resize(2 * sz(s)  + 10);
    pos.resize(sz(s) + 1);
    len[0] = 0, pa[0] = -1, idx = 0, pre = 0;
    rep(i, 0, sz(s)) ins(s[i] - 'a'), pos[i + 1] = pre;
  }

  void ins(int c) {
    I p = pre, np = ++ idx;
    pre = np; siz[np] = 1;
    len[np] = len[p] + 1;
    while(p != -1 && ch[p][c] == 0) ch[p][c] = np, p = pa[p];

    if(p == -1) pa[np] = 0;
    else {
      I q = ch[p][c];
      if(len[q] == len[p] + 1) pa[np] = q;
      else {
        I nq = ++ idx;
        len[nq] = len[p] + 1;
        ch[nq] = ch[q];
        pa[nq] = pa[q];
        pa[q] = pa[np] = nq;
        while(p != -1 && ch[p][c] == q) ch[p][c] = nq, p = pa[p];
      }
    }
  }

  v<v<I>> getpa() {
    v<v<I>> tree(SAM::idx + 1);
    rep(i, 1, SAM::idx + 1) tree[pa[i]].push_back(i);
    return tree;
  } 
};