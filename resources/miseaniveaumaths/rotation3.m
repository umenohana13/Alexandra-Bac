function [ R ] = rotation3( theta, x )
%ROTATION3 Summary of this function goes here
%   Detailed explanation goes here
    R = [cos(theta), -sin(theta), 0 ;
        sin(theta), cos(theta), 0 ;
        0, 0, 1] ;
    if (x == 1)
        S = [0,1,0;0,0,1;1,0,0]' ;
    else if (x == 2)
            S = [0,0,1 ;1,0,0; 0,1,0]' ;
        else
            S = eye(3) ;
        end
    end
    R = S * R * inv(S) ;
end

