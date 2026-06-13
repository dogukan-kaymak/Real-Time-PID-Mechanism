global s

s = serialport("COM6",9600);
configureCallback(s,"byte",9,@ReadDataOverSerial);

function ReadDataOverSerial(~,~)
    global s
   incomingData = read(s,5,"uint8");
   fprintf('%c', char(incomingData));
end
