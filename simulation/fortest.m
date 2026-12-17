clc;                            %dv
clear;                          %dv
close all;                      %dv

syms K11 K12 K21 K22 K31 K32 K41 K42 real           %dv
syms x1 x2 x3 x4 real;                              %dv
syms Ls Rs real;                                    %dv
syms we_virtual real;                               %dv
syms u1 u2 real;                                    %dv
syms curr1 curr2 real;                              %dv
syms Ts real;

x = [x1;x2;x3;x4];              %dv

u = [u1;u2];                    %dv

curr = [curr1;curr2];           %dv

K = [K11,K12;           %dv
     K21,K22;           %dv
     K31,K32;           %dv
     K41,K42;];         %dv

A = [-Rs/Ls,      0,      -1/Ls,        0;          %dv
       0,      -Rs/Ls,      0,         -1/Ls;       %dv
       0,         0,        0,      -we_virtual;    %dv
       0,         0,     we_virtual,      0;];      %dv

B = [1/Ls,  0;          %dv
     0,   1/Ls;         %dv
     0,    0;           %dv
     0,    0;];         %dv

C = [1, 0, 0, 0;        %dv
     0, 1, 0, 0;];      %dv

ans1 = Ts*((A-K*C)*x + B*u + K*curr) + x;
