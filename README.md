# Windows Video over HTTP

Projet en C pour capture l'écran windows et le stream en mjpeg via http.


## Fonctionnement

Le projet comporte 3 threads principaux :

| Thread      | Rôle                                                                                                 |
| ----------- | ---------------------------------------------------------------------------------------------------- |
| **Main**    | Lance les threads capture et serveur, y joint le triple buffer partagé                               |
| **Capture** | Capture l'écran et écrit dans le triple buffer partagé                                               |
| **Serveur** | Sert la page web (`index.html`) et gère les requêtes `/stream` et les ressources (`js`, `css`, etc.) |


**Capture Thread**


La capture se fait avec DXGI.
Pour l'instant, on capture toujours le dernier écran de la liste d'écrans disponibles.
On écrit ensuite dans une texture d3d11 et on la copie dans un buffer temporaire.
On lock de manière atomique un buffer dans le triple buffer partagé.
Libjpeg-turbo convertit la capture dans le buffer temporaire en JPEG directement dans le buffer lock.
On libére le buffer "lock".
On assigne l'index du buffer comme dernier index modifié.

**Server Thread**


Le serveur distribue une page index.html et charge les ressources (js, css, etc...).
Puis à l'arrivé d'un /stream, un thread sera créer pour diffuser la capture.
On récupére l'index du dernier buffer modifié et on lock ce buffer.
On envoie le buffer au client en une seule requete http.
On libère le buffer apres l'envoi.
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
    B -->|/*.html/css/js/json| E[Load ressources]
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
