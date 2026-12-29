local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -9.2
MapInfo.Camera.Z0 = 2.8
MapInfo.Camera.X1 = -2.95
MapInfo.Camera.Z1 = 9.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -2.9,
  Y0 = -2,
  Z0 = 15,
  X1 = -2.8,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 17,
  MapNo = 7,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -15,
  Y0 = -2,
  Z0 = 2.9,
  X1 = 0,
  Y1 = 2,
  Z1 = 2.8,
  Action = 0,
  MapType = 17,
  MapNo = 3,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 1000,
  Y = 1000,
  Z = 1000
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(168) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1706.lbn",
    X = -5.6541,
    Y = 0.0078,
    Z = 7.2576
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -6.498,
  Y = 0.0078,
  Z = 6.6072
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 45}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 40}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 1
MapInfo.PopTime = 5
SetFieldBgmNo(6)
