# Windows Video over HTTP

Projet en C pour capture l'écran windows et le stream en mjpeg via http.


## Fonctionnement

Le projet comporte 3 threads principaux :
- Main Thread : Sert a lancer les threads de capture et de serveur et a joindre le buffer partagé entre ces deux threads.
- Capture Thread : Sert a capturer l'écran et écrire dans un triple buffer partagé.
- Server Thread : Distribue une page web et stream la capture via mjpeg.


**Capture Thread**


La capture se faut via DXGI. Pour l'instant on capture toujours le dernier écran de la liste.
On écrit ensuite dans une texture d3d11 et on la ramene coté cpu dans un buffer temporaire.
On lock un buffer parmis les trois a disposition via une opération atomique.
Libjpeg-turbo transforme convertit directement le buffer temporaire en JPEG et écrit dans le buffer "lock".
On libére le buffer "lock".


**Server Thread**


Le server distribue une page index.html et charge les ressources (js, css, etc...).
Puis à l'arrivé d'un /stream, un thread sera créer pour stream la capture.
Ce thread lock un buffer et l'envoi au client.
On libere le buffer apres l'envoi.
Ce thread meurt à la déconnexion du client.


```mermaid
flowchart LR
subgraph gpu[GPU]
    dxgi[DXGI]
    d3d11[D3D11]
end
    
subgraph cpu[CPU]
    tmp[TEMP BUFFER]
    turbo[libjpeg-turbo]
    shared[TRIPLE BUFFER]   
end
    
subgraph capture[CAPTURE THREAD]
    dxgi --> d3d11
    d3d11 --> tmp
    tmp --> turbo --> shared
end

style gpu fill:#d4f8d4,stroke:#2f7d32,stroke-width:2px
style cpu fill:#d4d4f8,stroke:#2f327d,stroke-width:2px
```

```mermaid
flowchart LR
subgraph server[SERVER THREAD]
    A[HTTP Listener]

    A --> B{HTTP Request}
    B -->|/| C[index.html]
    B -->|/stream| D[Spawn thread]
    B -->|/other| E[Load ressources]
end
```

## Utilisation

Dans le navigateur, ouvrez: `http://localhost:8080`

## Build

Paramétrez vos librairies, sdk, compilateur dans le compile_config.ps1
Puis exécuter:
```powershell
./scripts/msvc.ps1
ou
./scripts/msys2.ps1
```
L'executable sera dans un dossier du style : app/msvc/x64/app.exe
