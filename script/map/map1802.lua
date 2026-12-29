local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 0
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 8.549999999999999
MapInfo.Camera.Z1 = 0.8
local1 = 0
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 8.6,
  Y0 = -2,
  Z0 = -13,
  X1 = 8.799999999999999,
  Y1 = 2,
  Z1 = -10,
  Action = 0,
  MapType = 18,
  MapNo = 3,
  PosNo = -1
}
if GetGameProgress() > 204 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 2.9,
    Y = 0.0078,
    Z = -8.8,
    Radius = 0.3,
    Action = 1,
    MapType = 19,
    MapNo = 0,
    PosNo = 0
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 3.2,
  Y = 0,
  Z = -2.5,
  Radius = 2,
  Action = 2,
  Script = "/script/event/evt_0203.lbn",
  GameProgL = 202,
  GameProgH = 202,
  EnableFlag = -1,
  DisableFlag = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -8.02,
  Y = 0.028,
  Z = 6.7
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -8.05,
  Y = 0,
  Z = 6.9697
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 202 and CheckGameFlag(33) == false then
  RegistFieldStartScript("/script/event/evt_0217.lbn")
end
if GetGameProgress() == 401 and CheckGameFlag(329) == true then
  RegistFieldStartScript("/script/event/evt_0428.lbn")
end
MapInfo.SurroundEffect = {
  {
    EfcID = 150,
    EfcPosX = 3.34,
    EfcPosY = 0.38,
    EfcPosZ = -9.43,
    EnableFlag = -1
  },
  {
    EfcID = 150,
    EfcPosX = 3.34,
    EfcPosY = 0.38,
    EfcPosZ = -8.18,
    EnableFlag = -1
  }
}
MapInfo.EfcNum = 2
if GetGameProgress() == 1000 then
else
  SetFieldBgmNo(4)
end
