local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = 5
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 4.8,
  Y0 = -2,
  Z0 = 5,
  X1 = 4.6,
  Y1 = 2,
  Z1 = 15,
  Action = 0,
  MapType = 0,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5,
  Y0 = -2,
  Z0 = 4.8,
  X1 = 15,
  Y1 = 2,
  Z1 = 4.6,
  Action = 0,
  MapType = 0,
  MapNo = 5,
  PosNo = -1
}
if GetGameProgress() >= 301 and GetGameProgress() <= 304 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 5.8,
    Y = 1.0078,
    Z = 7.75,
    Radius = 0.2,
    Action = 1,
    MapType = 71,
    MapNo = 0,
    PosNo = 3
  }
end
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = -9.318115,
  Y = 1.507812,
  Z = -6.51001
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0.3326,
  Y = 0.0078,
  Z = 0.7371
}
MapInfo.PosNum = local1
local1 = 0
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 56,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 7.1826,
  Y = 1.0078,
  Z = 5.9751,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
if GetGameProgress() == 301 then
  RegistFieldStartScript("/script/event/evt_0302.lbn")
end
SetFieldBgmNo(2)
