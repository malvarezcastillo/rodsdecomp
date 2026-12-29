LoadMesData("msg_pro_eventnpc.msg")
if GetGameProgress() >= 400 and GetGameProgress() <= 411 then
  SetMes(1)
elseif GetGameProgress() >= 413 and GetGameProgress() <= 417 then
  SetMes(2)
end
UnloadMesData()
