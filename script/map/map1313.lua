local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.2
MapInfo.Camera.Z0 = 5.8
MapInfo.Camera.X1 = 0.15
MapInfo.Camera.Z1 = 12.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 0.2,
  Y0 = -2,
  Z0 = 6,
  X1 = 0.4,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 13,
  MapNo = 14,
  PosNo = -1
}
if GetGameProgress() >= 202 then
  local1 = local1 + 1
  MapInfo.Area[local1] = {
    Type = 0,
    X = -4.2,
    Y = 0.0078,
    Z = 10.8,
    Radius = 0.2,
    Action = 1,
    MapType = 18,
    MapNo = 1,
    PosNo = 3
  }
end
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
  X = -3.5315,
  Y = 0.0078,
  Z = -8.9902
}
MapInfo.PosNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -4.7412,
  Y = 0.0078,
  Z = 7.397
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.9883,
  Y = 0.0078,
  Z = 8.8035
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.6616,
  Y = 0.0078,
  Z = 7.0203
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 25}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 0}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 4
local1 = 0
if CheckGameFlag(1944) == false or CheckGameFlag(1947) == true then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 35,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/pro0200_17.lbn",
    X = -4.74,
    Y = 0.0078,
    Z = 8.95,
    Rot = 2
  }
end
MapInfo.FixNpcInfoNum = local1
if CheckGameFlag(87) == false then
  RegistFieldStartScript("/script/event/fieldmap_in.lbn")
end
OnGameFlag(87)
if CheckGameFlag(1527) == true then
  OnGameFlag(1547)
end
if CheckGameFlag(1527) == true and CheckGameFlag(1547) == true and CheckGameFlag(1551) == false and GetChrType(1) ~= -1 and IsNoClassChange(1) == true or GetChrType(2) ~= -1 and IsNoClassChange(2) == true then
  RegistFieldStartScript("/script/sub03/sub_0074g.lbn")
end
if GetGameProgress() == 202 and CheckGameFlag(32) == false then
  RegistFieldStartScript("/script/event/evt_0221.lbn")
end
SetFieldBgmNo(5)
