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
MapInfo.Camera.Z0 = -5
MapInfo.Camera.X1 = -5
MapInfo.Camera.Z1 = 5
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4.9,
  Y0 = -2.5,
  Z0 = -1.5,
  X1 = -4.7,
  Y1 = 2.5,
  Z1 = 3.5,
  Action = 0,
  MapType = 16,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -13.5,
  Y0 = -2.5,
  Z0 = 5.1,
  X1 = -12,
  Y1 = 2.5,
  Z1 = 5.3,
  Action = 0,
  MapType = 16,
  MapNo = 6,
  PosNo = -1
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
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(159) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1603.lbn",
    X = -10.1975,
    Y = 1.0078,
    Z = -3.082
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -9.2334,
  Y = 1.0078,
  Z = 0.008099999999999996
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.0796,
  Y = 1.0078,
  Z = 1.9524
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -9.1475,
  Y = 1.0078,
  Z = 2.5164
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.6514,
  Y = 0.5078,
  Z = 2.1404
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 64}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(6)
