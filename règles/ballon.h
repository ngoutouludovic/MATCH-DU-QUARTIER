#pragma once

struct Ballon {
    float x = 400;
    float y = 300;
    float vx = 0;
    float vy = 0;

    void avancer() {
        x += vx;
        y += vy;
        vx *= 0.95f;
        vy *= 0.95f;
    }
    void dansFlaque() {
        vx *= 0.5f;
        vy *= 0.5f;
    }
    void surPente() {
        vy += 0.3f; // la pente entraine le ballon vers un but
    }
    void tirerVers(float cibleX, float cibleY, float puissance) {
        vx = (cibleX - x) * 0.05f * puissance;
        vy = (cibleY - y) * 0.05f * puissance;
    }
};