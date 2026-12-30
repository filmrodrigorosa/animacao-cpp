# Animação em C++ com o OpenCode

Quer ver o canguru pular no cais? Comece pelo quadro 59. É o ponto alto do salto e dá pra descobrir rapidinho se as orelhas vão sair da tela.

Esta é a skill **animacao-cpp** do tutorial do Rodrigo Rosa. Ela orienta o assistente a transformar uma ideia em planos, definir câmera e luz, testar poses e montar o MP4 com FFmpeg. O exemplo é uma versão didática da cena, com 5 segundos, 120 quadros e duas opções de luz. Você pode trocar o personagem, o cenário e o movimento.

## 1. Instale no seu projeto

Baixe o [OpenCode](https://opencode.ai/download), abra uma pasta de projeto e escolha **Build**. Cole o pedido abaixo.

> Instale a skill animacao-cpp de https://github.com/filmrodrigorosa/animacao-cpp só no projeto atual. Leia o README e copie SKILL.md e canguru.cpp para .opencode/skills/animacao-cpp/ na raiz do projeto. Confira se os arquivos são texto válido. Se já houver uma versão minha, preserve-a. Por enquanto, só confirme os caminhos.

Também dá pra baixar em **Code → Download ZIP**, extrair e copiar os dois arquivos manualmente. A estrutura segue a [documentação de skills do OpenCode](https://opencode.ai/docs/skills/).

```text
meu-projeto/
└── .opencode/
    └── skills/
        └── animacao-cpp/
            ├── SKILL.md
            └── canguru.cpp
```

Abra uma nova sessão na mesma pasta. Se a skill não aparecer, confira se não ficou uma pasta extra entre `animacao-cpp` e `SKILL.md`. Você também pode pedir ao assistente que leia o arquivo pelo caminho acima.

## 2. Teste um único quadro

> Use a skill animacao-cpp. Confira se tenho um compilador C++17, FFmpeg e ffprobe. Explique o que estiver faltando antes de instalar qualquer coisa. Se estiver tudo pronto, copie o exemplo para a pasta de trabalho, compile e me mostre só o quadro 59 em 640 × 360, com luz de dia. Pare aí.

O exemplo precisa de um compilador com suporte a C++17 e de [FFmpeg](https://ffmpeg.org/download.html) com libx264. O computador calcula os quadros localmente. A disponibilidade e os limites do modelo de IA dependem da opção selecionada.

## 3. Confira o movimento

> Agora faça uma prancha com os quadros 0, 15, 40, 48, 59, 71, 76 e 88. Confira se os pés ficam apoiados antes do salto, se a cauda vem depois do quadril e se o personagem absorve o peso no pouso. Gere uma prévia de cinco segundos a 24 fps.

## 4. Troque a luz e exporte

> Faça uma versão de fim de tarde do quadro 59, mantendo o mesmo enquadramento. Se o personagem estiver inteiro no quadro, exporte a animação em 1920 × 1080, 24 fps, com quatro amostras temporais. Guarde a versão de dia e me mostre onde ficou o MP4.

O exemplo é silencioso e usa sombras projetadas simples. Reserve cerca de 750 MB para os quadros intermediários em Full HD. Os comandos para rodar tudo manualmente estão em [SKILL.md](SKILL.md). O código está em [canguru.cpp](canguru.cpp).

## 5. Crie outra cena

> Tenho uma narração e referências na pasta do projeto. Divida a fala em planos, proponha a ficha de cada cena e me diga o que você mediu e o que estimou. Antes do vídeo inteiro, quero conferir um quadro de cada plano.

Se você ainda estiver escrevendo, peça três histórias com desfechos diferentes e escolha uma antes de partir para a narração. Um bom primeiro ajuste é manter o personagem e mudar uma coisa por vez. Experimente pedir que a câmera se aproxime uma unidade ao longo de 24 quadros.
