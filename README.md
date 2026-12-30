# PAD Continuo R36S

Sintetizador de pad contínuo para R36S com ArkOS e para navegador. Combine três camadas, escolha entre 18 estruturas harmônicas e ajuste os filtros, o reverb, o shimmer e a equalização enquanto toca.

[Baixar o instalador do R36S](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/instalador/PAD_Continuo_R36S_v2.zip) · [Manual dos controles](padtrio2/LEIA-ME.txt) · [Baixar o simulador](https://github.com/leandrocamargoclaro/Pad-Continuo-R36S/raw/main/PAD_Continuo_R36S.html)

## Simulador Web

Abra o [simulador online do proprietário](https://padtrio-r36s-lc.leandrocamargoclaro.chatgpt.site) com a conta autorizada. Para usar sem essa conta, baixe o arquivo HTML acima e abra no Chrome ou Safari. O motor de áudio está incorporado ao arquivo. A página de código do GitHub exibe o HTML como texto.

Comece com o volume baixo e pressione **Tocar pad**. As setas horizontais transpõem um semitom e as verticais, um tom. Use **X** para alternar maior e menor, **Y** para mudar as sétimas e **Espaço** para parar. Os ajustes salvos ficam no navegador.

## Instalação no R36S

A versão 2.0 para Linux ARM64 é experimental. A validação no aparelho físico está pendente.

1. Desligue o console e faça uma cópia de segurança do cartão.
2. Extraia o ZIP da pasta [instalador](instalador/) em `EASYROMS/ports/`. Mantenha `PAD Continuo R36S.sh` e `padtrio2/` lado a lado.
3. Ejete o cartão, ligue o console e abra **Ports → PAD Continuo R36S**.
4. Calibre os controles. Pressione **A** para sustentar o som e **B** para editar as camadas.

Ao atualizar, preserve os ajustes da pasta `padtrio2`. Remova o atalho antigo `PadTrio2.sh` apenas após testar o novo.

![Tela do aplicativo para R36S em modo ao vivo](PAD_Continuo_R36S.png)

## Desenvolvimento

O [aplicativo nativo](padtrio2/src/trio.c) usa SDL2. O manual inclui o comando de compilação. Consulte a [licença da fonte](padtrio2/fonte.txt).

O [motor Web](web/synth.c) usa WebAssembly. Para gerar os arquivos HTML a partir do binário incluído, execute `python3 web/build.py` na raiz do projeto. O script gera `index.html` e `PAD_Continuo_R36S.html` com o mesmo conteúdo. A página inicial também pode ser hospedada em um servidor estático.

Para recompilar o motor com Zig 0.17.1 e gerar as páginas, execute na raiz do projeto

```sh
zig cc -target wasm32-wasi -O3 -mexec-model=reactor -Wl,--export=init -Wl,--export=render -Wl,--export=set web/synth.c -o web/synth.wasm
python3 web/build.py
```

Para verificar a integridade dos arquivos de distribuição no macOS, execute `shasum -a 256 -c SHA256SUMS`.
