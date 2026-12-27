# -*- coding: utf-8 -*-
"""Streamlit showcase for the OpenGL/GLUT course exercises.

These are native C++/OpenGL desktop programs (they cannot run inside a browser),
so this page is a web showcase: it renders the project README and the build/run
steps. Run:  streamlit run streamlit_app.py
"""
import pathlib

import streamlit as st

st.set_page_config(page_title="OpenGL Course — Showcase", page_icon="🎮", layout="wide")
st.title("🎮 OpenGL / GLUT Course Exercises")
st.caption("Computer Graphics course · FreeGLUT demos: ball · revision · basketball")

st.info(
    "These are native Windows desktop apps built with 64-bit FreeGLUT (MinGW). "
    "They run locally, not in the browser — this page is the project showcase. "
    "Grab the `.cpp` sources from this repo and build them with the command below."
)

st.subheader("Build (MSYS2 UCRT64 / MinGW)")
st.code(
    "g++ ball.cpp -o ball.exe -lfreeglut -lopengl32 -lglu32 -lgdi32 -luser32 -static",
    language="bash",
)

readme = pathlib.Path("README.md")
st.subheader("README")
if readme.exists():
    st.markdown(readme.read_text(encoding="utf-8"))
else:
    st.markdown("_No README found in this repository._")
