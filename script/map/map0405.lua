local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = 8
MapInfo.Camera.Z0 = -11
MapInfo.Camera.X1 = 14.5
MapInfo.Camera.Z1 = 0.5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 8.2,
  Y = 0.0078,
  Z = -2,
  Radius = 0.2,
  Action = 1,
  MapType = 4,
  MapNo = 2,
  PosNo = 1
}
if GetGameProgress() >= 800 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = 10.3,
    Y = 0.5078,
    Z = -10.5,
    Radius = 0.2,
    Action = 1,
    MapType = 22,
    MapNo = 2,
    PosNo = 2
  }
end
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 11.8,
  Y = 1.0078,
  Z = -7.57,
  Radius = 0.2,
  Action = 1,
  MapType = 52,
  MapNo = 0,
  PosNo = 3
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 1,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 4.1,
  Y = 0.0078,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 11,
  Y = 0.0078,
  Z = -11.5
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
  ID = 8,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 13.4834,
  Y = 1.0078,
  Z = -7.3,
  Rot = 0
}
local1 = local1 + 1
MapInfo.FixNpcInfo[local1] = {
  ID = 5,
  Size = 2,
  Attr = 2,
  ScriptName = "",
  X = 9.2634,
  Y = 0.57078,
  Z = -3.9844,
  Rot = 1
}
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(3)
