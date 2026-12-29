local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12.3
MapInfo.Camera.Z0 = 5.7
MapInfo.Camera.X1 = -5.95
MapInfo.Camera.Z1 = 12
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.9,
  Y0 = -2,
  Z0 = 6,
  X1 = -5.7,
  Y1 = 2,
  Z1 = 12,
  Action = 0,
  MapType = 26,
  MapNo = 13,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -12.3,
  Y = 0.0078,
  Z = 11.05,
  Radius = 0.2,
  Action = 1,
  MapType = 27,
  MapNo = 3,
  PosNo = 1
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
  X = 11.3,
  Y = 0.5078,
  Z = -11.5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(130) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2612.lbn",
    X = -10.9836,
    Y = 0.0078,
    Z = 7.45703
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.895,
  Y = 0.0078,
  Z = 6.9182
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.9551,
  Y = 0.0078,
  Z = 8.7991
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.2292,
  Y = 0.0078,
  Z = 8.7991
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 8
SetFieldBgmNo(8)
