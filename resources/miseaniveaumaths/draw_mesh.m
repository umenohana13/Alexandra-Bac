function [ ] = draw_mesh( V, E )
%DRAW_MESH Summary of this function goes here
%   Detailed explanation goes here
    hold on
    axis equal
    for i=1:size(E,2)
        plot3([V(1,E(1,i)), V(1,E(2,i))], [V(2,E(1,i)), V(2,E(2,i))], [V(3,E(1,i)), V(3,E(2,i))], 'b')
    end
    plot3(V(1,:), V(2,:), V(3,:), '.r')
end

