clear;                                  %dv
clc;                                    %dv
close all;                              %dv

lamda = [-3001,-3001,-3000,-3000];      %dv

Ls = 7.5e-6;                          %dv
Rs = 0.04373;                           %dv

B = [1/Ls,  0;                          %dv
     0,   1/Ls;                         %dv
     0,    0;                           %dv
     0,    0;];                         %dv

C = [1, 0, 0, 0;                        %dv
     0, 1, 0, 0;];                      %dv

we_virtual_BreakPoint = -3000:10:3000;          %dv
K=zeros(4,2,length(we_virtual_BreakPoint));     %dv

for i = 1:1:length(we_virtual_BreakPoint)                       %dv
    A = [-Rs/Ls,      0,      -1/Ls,        0;                  %dv
           0,      -Rs/Ls,     0,         -1/Ls;                %dv
           0,        0,       0,     -we_virtual_BreakPoint(i); %dv
           0,        0,  we_virtual_BreakPoint(i),      0;];    %dv
    rank_Qc = rank([C',A'*C',A'^2*C',A'^3*C']);                 
    if rank_Qc == 4
        K(:,:,i) = place(A',C',lamda)';                         %dv
    else
        K(:,:,i) = nan(4,2);
    end
end



K11 = extract(K,1,1,length(we_virtual_BreakPoint));     %dv
K12 = extract(K,1,2,length(we_virtual_BreakPoint));     %dv
K21 = extract(K,2,1,length(we_virtual_BreakPoint));     %dv
K22 = extract(K,2,2,length(we_virtual_BreakPoint));     %dv
K31 = extract(K,3,1,length(we_virtual_BreakPoint));     %dv
K32 = extract(K,3,2,length(we_virtual_BreakPoint));     %dv
K41 = extract(K,4,1,length(we_virtual_BreakPoint));     %dv
K42 = extract(K,4,2,length(we_virtual_BreakPoint));     %dv

for_test = 0.00000702726666*we_virtual_BreakPoint.^2 - 63.2454;

figure;
% plot(we_virtual_BreakPoint,K11);
hold on;
plot(we_virtual_BreakPoint,K42);
% plot(we_virtual_BreakPoint,for_test);
% plot(K21);
% plot(K22);
% plot(K31);
% plot(K32);
% plot(K41);
% plot(K42);
grid on;


clearvars -except we_virtual_BreakPoint K11 K12 K21 K22 K31 K32 K41 K42;

function Kij = extract(K,i,j,length)
    Kij = zeros(length,1);              %dv
    for k = 1:1:length                  %dv
        Kij(k)=K(i,j,k);                %dv
    end                                 %dv
end