local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -3.15
MapInfo.Camera.Z0 = -9.2
MapInfo.Camera.X1 = 3.2
MapInfo.Camera.Z1 = -2.85
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3.2,
  Y0 = -2,
  Z0 = -9,
  X1 = -3.4,
  Y1 = 2,
  Z1 = -3,
  Action = 0,
  MapType = 75,
  MapNo = 5,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -3,
  Y0 = -2,
  Z0 = -2.8,
  X1 = 3,
  Y1 = 2,
  Z1 = -2.6,
  Action = 0,
  MapType = 75,
  MapNo = 11,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 0
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = -2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 0,
  Y = 0,
  Z = 2
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 2,
  Y = 0,
  Z = 0
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(176) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7506.lbn",
    X = -2.0579,
    Y = 0.0078,
    Z = -5.3491
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -0.56,
  Y = 0.0078,
  Z = -7.95
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.1,
  Y = 0.0078,
  Z = -7.38
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = -6.2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 1.17,
  Y = 0.0078,
  Z = -5.6
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)
