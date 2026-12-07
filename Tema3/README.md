# Tema 3

1. Supraincarcarea operatorilor: `Punct` (operatori membri si friend), `Poligon` (`[]`, `+=`, `==`, `<<`, copy si move `operator=`)
2. Mostenire, functii virtuale, pur virtuale, interfete: `IForma`, `IScalabil` -> `Forma` (abstracta) -> `Cerc`, `Poligon`
3. Namespaces: `geometrie`, `geometrie::metric`, `geometrie::imperial`

## Build

```
cmake -S . -B build
cmake --build build
./build/tema3
```
