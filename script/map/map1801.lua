local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -8.549999999999999
MapInfo.Camera.Z0 = -15.2
MapInfo.Camera.X1 = 0.2
MapInfo.Camera.Z1 = 1.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.6,
  Y0 = -2,
  Z0 = -4,
  X1 = -8.799999999999999,
  Y1 = 2,
  Z1 = -1,
  Action = 0,
  MapType = 18,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -2.8,
  Y = 0.235,
  Z = -8.8,
  Radius = 0.3,
  Action = 1,
  MapType = 13,
  MapNo = 13,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -3.55,
  Y = 0.0078,
  Z = -8.6
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -16.77,
  Y = 0.0078,
  Z = 5.06
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.84,
  Y = 0.0078,
  Z = 9.82
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
if GetGameProgress() == 202 and CheckGameFlag(32) == false then
  RegistFieldStartScript("/script/event/evt_0216.lbn")
elseif GetGameProgress() == 401 and CheckGameFlag(10) == false then
  RegistFieldStartScript("/script/event/evt_0401.lbn")
elseif CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.7959,
  Y = 0.0078,
  Z = -10.9514
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.9624,
  Y = 0.0078,
  Z = -8.5696
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -3.209,
  Y = 0.0078,
  Z = -3.2563
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.3938,
  Y = 0.0078,
  Z = -0.9958
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.6235,
  Y = 0.0078,
  Z = -2.7065
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 10}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 4
MapInfo.PopTime = 4
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = -2.76,
    EfcPosY = 0.38,
    EfcPosZ = -5.67,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -3.76,
    EfcPosY = 0.38,
    EfcPosZ = -5.67,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -7.83,
    EfcPosY = 0.38,
    EfcPosZ = -3,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = -7.83,
    EfcPosY = 0.38,
    EfcPosZ = -1.75,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 4
if GetGameProgress() == 201 then
  SetFieldBgmNo(9)
else
  SetFieldBgmNo(4)
end
