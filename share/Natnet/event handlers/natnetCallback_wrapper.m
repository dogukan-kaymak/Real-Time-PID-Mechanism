function natnetCallback_wrapper(~, evnt)
    figs = findall(0, 'Type', 'figure');
    appHandle = [];
    for i = 1:length(figs)
        if isappdata(figs(i), 'AppHandle')
            appHandle = getappdata(figs(i), 'AppHandle');
            break;
        end
    end

    if isempty(appHandle) || ~isvalid(appHandle)
        return;
    end

    data  = evnt.data;
    rbnum = 1;
    x_mm = data.RigidBodies(rbnum).x * 1000;
    z_mm = data.RigidBodies(rbnum).z * 1000;

    appHandle.natnetX = x_mm;
    appHandle.natnetZ = z_mm;

    % ✅ NATNET panelindeki label'ları güncelle
    if isvalid(appHandle.NatNetXLabel)
        appHandle.NatNetXLabel.Text = sprintf('NatNetX : %.1f mm', x_mm);
        appHandle.NatNetZLabel.Text = sprintf('NatNetZ :  %.1f mm', z_mm);
    end
end
