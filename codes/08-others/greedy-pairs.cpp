ll r, g, b; cin >> r >> g >> b;
ll sum = r + g + b, mx = max({r, g, b});
cout << min(sum - mx, sum / 2) << '\n';