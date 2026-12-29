local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 3.85
MapInfo.Camera.Z0 = -4.5
MapInfo.Camera.X1 = 12
MapInfo.Camera.Z1 = 3.9
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.5,
  Y0 = -2.5,
  Z0 = -4.6,
  X1 = 8.5,
  Y1 = 2,
  Z1 = -4.3999999999999995,
  Action = 0,
  MapType = 25,
  MapNo = 2,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 3.5999999999999996,
  Y0 = -2.5,
  Z0 = -4.5,
  X1 = 3.8,
  Y1 = 2,
  Z1 = -0.5,
  Action = 0,
  MapType = 25,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 9,
  Y0 = -2.5,
  Z0 = 4,
  X1 = 12,
  Y1 = 2,
  Z1 = 4.2,
  Action = 0,
  MapType = 25,
  MapNo = 8,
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
if CheckGameFlag(124) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre2505.lbn",
    X = 5.4316,
    Y = 0.0078,
    Z = -2.175
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 9.2305,
  Y = 0.0078,
  Z = -2.7224
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.0366,
  Y = 0.0078,
  Z = -0.2605
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 10.0105,
  Y = 0.0078,
  Z = -0.2605
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.4771,
  Y = 0.0078,
  Z = 0.2581
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.1018,
  Y = 0.0078,
  Z = 2.2095
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 18}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 12
SetFieldBgmNo(8)
