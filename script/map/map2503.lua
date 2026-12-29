local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -12
MapInfo.Camera.Z0 = -4.5
MapInfo.Camera.X1 = -4.05
MapInfo.Camera.Z1 = 3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = 0.5,
  X1 = -3.8,
  Y1 = 2.5,
  Z1 = 3.5,
  Action = 0,
  MapType = 25,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -4,
  Y0 = -2,
  Z0 = -2.5,
  X1 = -3.8,
  Y1 = 2.5,
  Z1 = -0.5,
  Action = 0,
  MapType = 25,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -12,
  Y0 = -2.5,
  Z0 = 4,
  X1 = -9.5,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 25,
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
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -9.7918,
  Y = 0.0078,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(193) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2503.lbn",
    X = -10.43,
    Y = 0.0078,
    Z = -2.15136
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -10.6196,
  Y = 0.0078,
  Z = -2.2043
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.3899,
  Y = 0.0078,
  Z = -2.2043
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -10.3572,
  Y = 0.0078,
  Z = 1.2356
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -6.9954,
  Y = 0.0078,
  Z = 2.1128
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 8}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 8
SetFieldBgmNo(8)
