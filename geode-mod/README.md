# Aorus para Geode (experimental)

Este diretório contém um mod separado do aplicativo Qt. O alvo é **Windows,
Geometry Dash 2.2091 e Geode 6.1.0**. É uma primeira implementação que ainda
não foi compilada nem testada no jogo. O visual do aplicativo Qt permanece
inalterado; o menu personalizado ainda **não está integrado** ao jogo. Por
ora, os controles ficam nas configurações do mod no Geode.

## Compilar no Windows

Instale o SDK do Geode 6.1.0, a CLI do Geode, CMake e as ferramentas C++ do
Visual Studio, seguindo a documentação oficial do Geode. Configure `GEODE_SDK`
para a pasta do SDK. No terminal, dentro de `geode-mod`, execute:

```powershell
geode build
```

A CLI gera o arquivo `.geode` na pasta de build (e pode instalá-lo, conforme a
configuração da CLI). Caso não seja instalado automaticamente, copie-o para a
pasta `geode/mods` da instalação do Geometry Dash e reinicie o jogo. Abra as
configurações de Aorus no Geode para ativar Noclip, FPS Bypass e escolher FPS.

## Limitações importantes

- Noclip intercepta mortes por objetos em `PlayLayer`; outras causas de morte,
  editor, interações e mods incompatíveis não foram testados. O mod **não**
  bloqueia salvamento de progresso ou conclusões. Use em níveis de teste ou
  com uma cópia dos dados e evite registrar conquistas indevidas.
- FPS Bypass solicita um intervalo de renderização; VSync, configurações do jogo
  ou outros mods podem sobrescrevê-lo ou limitar o FPS. Ao desativá-lo, o
  intervalo anterior é restaurado. Alterações externas feitas enquanto ativo
  não são rastreadas.
- O menu Qt não controla esse mod e suas preferências não são compartilhadas.
  A integração visual no jogo e os testes no Windows ainda são necessários.
