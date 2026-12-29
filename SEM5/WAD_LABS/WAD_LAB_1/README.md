# WAD Lab 1: Personal Portfolio and CV

A static personal portfolio/CV website built with HTML, CSS, and a small amount of JavaScript. It introduces the profile owner and presents experience and activities, education, skills, languages, and a contact section.

## Project files

- `index.html` — page structure, content, multilingual greeting animation, and client-side contact form validation/confirmation.
- `vai.css` — page layout, visual styling, and responsive presentation.
- `profile.png` — image displayed in the hero section.

## Run locally

No build step or package installation is required. From this directory, start a local web server:

```sh
python3 -m http.server 8000
```

Then open <http://localhost:8000> in a browser. The stylesheet loads Google Fonts from the internet; fallback fonts are provided.

## Note

The contact form currently displays a confirmation in the browser but does not send or store submitted messages; a backend or form service would be needed for that.