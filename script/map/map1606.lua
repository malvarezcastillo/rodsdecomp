local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -14
MapInfo.Camera.Z0 = 4.8
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = 14
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -13.5,
  Y0 = -2.5,
  Z0 = 4.9,
  X1 = -12,
  Y1 = 2.5,
  Z1 = 4.7,
  Action = 0,
  MapType = 16,
  MapNo = 3,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2.5,
  Z0 = 6,
  X1 = -4.7,
  Y1 = 2.5,
  Z1 = 13,
  Action = 0,
  MapType = 16,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -12.5,
  Y = 0.0078,
  Z = 12.35,
  Radius = 0.2,
  Action = 1,
  MapType = 94,
  MapNo = 0,
  PosNo = 0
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
  X = 0.9,
  Y = 0.3578,
  Z = -10.700000000000001
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(160) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1606.lbn",
    X = -11.3496,
    Y = 0.5078,
    Z = 9.3398
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -11.1264,
  Y = 0.5078,
  Z = 6.09
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.2727,
  Y = 0.5078,
  Z = 6.5996
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.47436,
  Y = 0.0078,
  Z = 10.5859
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.547363,
  Y = 0.5078,
  Z = 9.66284
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
SetFieldBgmNo(6)
