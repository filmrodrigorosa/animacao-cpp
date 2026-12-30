---
name: animacao-cpp
description: Produza animações 3D e motion graphics em C++17 com FFmpeg. Use para transformar uma ideia, fala ou referência em cena editável, testar poses e câmera, renderizar quadros e montar um MP4. Inclui um exemplo de canguru no cais.
---

# Animação em C++ para quem está começando

Trabalhe na pasta do projeto. Responda no idioma do usuário. Traduza cada decisão em algo que ele consiga conferir na tela. Se ele pediu só uma ideia, um prompt, um diagnóstico ou uma imagem, encerre nessa etapa.

## Comece com um teste pequeno

1. Identifique o sistema, a pasta e os arquivos que pertencem à cena. Confira um compilador C++17 disponível (c++, clang++, g++ ou cl), FFmpeg e, se disponível, ffprobe. Verifique se o FFmpeg tem um codificador H.264, como libx264. Se algo faltar, explique o que falta para aquele sistema e peça permissão antes de instalar. Não troque um modelo gratuito por um pago sem autorização.
2. Separe as referências, o código, os testes e as entregas. Use pastas novas para cada render. Reaproveite o material aprovado e trabalhe numa cópia do código ao testar variações. Não envie arquivos para serviços externos sem autorização.
3. Para o tutorial do canguru, use o arquivo [canguru.cpp](canguru.cpp) ao lado deste SKILL.md. Copie-o para a pasta de trabalho antes de compilar. Se o pedido for outra cena, adapte a geometria e os movimentos ao assunto pedido. Evite inserir o canguru em projetos sem relação com o exemplo.

## Planeje pela fala e pelas referências

- Se a ideia ainda estiver aberta, ofereça três histórias curtas com ações visíveis, obstáculo e desfecho diferentes. Use referências para entender estrutura e ritmo. Escreva uma história original.
- Se houver narração, meça a duração do áudio primeiro. Na falta dele, indique quais tempos são provisórios. Para voz sintética, diferencie geração local de serviços online. Só envie o texto a um serviço com autorização. Não invente uma faixa de voz para uma animação silenciosa.
- Faça a decupagem com início, fim, fala, ação e câmera. Converta cada limite absoluto de tempo em quadro por arredondamento de segundos × fps. O fim de um plano é o início do próximo. Evite somar durações já arredondadas.
- Use as referências disponíveis de personagem, ambiente e composição. Em uma ficha curta registre o que foi medido, estimado ou escolhido. Fixe proporções, cores, escala, posição dos pés, direção da luz, posição e alvo da câmera. Se não houver imagens, proponha valores iniciais e identifique-os como escolhas.
- Converta pedidos vagos em mudanças que possam ser comparadas. Por exemplo, aproxime a câmera de 6,3 para 4,3 unidades em 24 quadros mantendo o alvo e a lente. Confira se as orelhas ainda cabem no ponto alto do salto.

## Monte e revise

Crie uma função que calcule o estado da cena a partir do número do quadro. Separe câmera, iluminação, geometria e movimento. Para 3D, use perspectiva e profundidade reais. Para gráficos, mantenha o texto legível, use uma fonte que contenha os acentos e componha entradas e saídas no tempo da fala.

Comece com um quadro pequeno. Ao construir uma cena nova, valide primeiro o cenário e depois o personagem. Monte uma prancha com as poses principais e cheque contato com o piso, silhueta, margens e continuidade. Para uma mudança de luz, preserve câmera, geometria e tempo. Para uma revisão de movimento, preserve o restante da cena.

Se o usuário quiser avaliar o teste, apresente-o e aguarde. Se já pediu o vídeo completo, confira a prévia e corrija os problemas antes de seguir. Se o custo de processamento ou espaço for alto, estime-o e ofereça uma prévia leve.

## Exemplo executável

O exemplo usa blocos em perspectiva, teste de profundidade e sombras projetadas. Tem 120 quadros a 24 fps. O personagem começa a abaixar no quadro 15, decola no 48, chega ao alto entre 59 e 60, toca o cais no 71, absorve o peso no 76 e se recupera no 88. A cauda segue o quadril com atraso de três a cinco quadros. Confira as orelhas na subida e a sombra no pouso.

Execute os comandos na pasta que contém a cópia do código. No macOS ou Linux, use o compilador disponível.

```sh
c++ -std=c++17 -O2 canguru.cpp -o canguru
./canguru teste01 59 59 640 dia 1
ffmpeg -n -i teste01/q0059.ppm -frames:v 1 teste01/salto.png
```

No Windows com MinGW use `g++ -std=c++17 -O2 canguru.cpp -o canguru.exe`. No terminal de desenvolvedor do Visual Studio use `cl /std:c++17 /EHsc /O2 /utf-8 canguru.cpp /Fe:canguru.exe`. No PowerShell execute `.\canguru.exe` no lugar de `./canguru`.

Os argumentos são pasta nova, primeiro quadro, último quadro **inclusivo**, largura, luz e amostras temporais. O exemplo aceita quadros de 0 a 119, largura de 160 a 3840 em múltiplos de 32, luz `dia` ou `tarde` e 1 a 16 amostras. A altura acompanha 16:9. Cada PPM usa aproximadamente largura × altura × 3 bytes. Evite escrever os quadros em pastas com arquivos anteriores.

Para uma prévia e uma prancha de oito poses, rode os comandos abaixo. Execute-os no terminal, fora de um arquivo .bat.

```sh
./canguru previa01 0 119 640 dia 2
ffmpeg -n -framerate 24 -i previa01/q%04d.ppm -vf "select='eq(n,0)+eq(n,15)+eq(n,40)+eq(n,48)+eq(n,59)+eq(n,71)+eq(n,76)+eq(n,88)',scale=320:180,tile=4x2" -frames:v 1 previa01/poses.png
ffmpeg -n -framerate 24 -i previa01/q%04d.ppm -c:v libx264 -crf 18 -pix_fmt yuv420p -movflags +faststart previa01/salto.mp4
```

Para comparar luz, renderize o mesmo quadro em outra pasta com `tarde`. Para mudar a ação, edite `height`, `bend` e `kangaroo`. A câmera fica em `render` e o cais em `background`. Ao adaptar a duração, atualize também o limite de quadros e os tempos das poses.

## Entrega

Respeite resolução, duração e fps pedidos. Em projetos sem especificação, use 640 × 360 para testar e 1920 × 1080 a 24 fps como opção de entrega. Para suavizar bordas, renderize maior e reduza com Lanczos quando houver espaço. Amostras temporais suavizam o movimento. O exemplo usa sombras de borda dura. Se forem solicitadas sombras suaves, implemente e valide a penumbra antes de prometer esse resultado.

Exemplo de saída em Full HD com a mesma duração e luz de fim de tarde.

```sh
./canguru final01 0 119 1920 tarde 4
ffmpeg -n -framerate 24 -i final01/q%04d.ppm -c:v libx264 -crf 17 -pix_fmt yuv420p -movflags +faststart final01/canguru.mp4
ffprobe -v error -select_streams v:0 -show_entries stream=width,height,avg_frame_rate,nb_frames,duration final01/canguru.mp4
```

Se houver voz, monte o áudio alinhado à decupagem e confira as primeiras e últimas palavras antes de encerrar. Evite truncar a narração. Verifique a contagem de quadros, assista a trechos do início, do meio e do fim e sinalize o que não conseguiu testar. Entregue o caminho do MP4, o código editável e os comandos para reproduzir o resultado. Guarde os parâmetros e as decisões úteis para a próxima cena.
