const int B = 20;
int sub[1 << B], sup[1 << B];

void sos() {
  for (int i = 0; i < B; i++) {
    for (int m = 0; m < (1 << B); m++) {
      if (m >> i & 1) sub[m] += sub[m ^ (1 << i)];
      else sup[m] += sup[m | (1 << i)];
    }
  }
}