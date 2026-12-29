local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -8.5
MapInfo.Camera.Z0 = -0.2
MapInfo.Camera.X1 = -0.45
MapInfo.Camera.Z1 = 10
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -8.5,
  Y0 = -2,
  Z0 = -0.1,
  X1 = -2.5,
  Y1 = 2,
  Z1 = -0.30000000000000004,
  Action = 0,
  MapType = 32,
  MapNo = 0,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -0.4,
  Y0 = -2,
  Z0 = 3,
  X1 = -0.2,
  Y1 = 2,
  Z1 = 10,
  Action = 0,
  MapType = 32,
  MapNo = 2,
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
  X = -13.091099999999999,
  Y = 0.0078,
  Z = 15.3026
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(188) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre3201.lbn",
    X = -3.7437,
    Y = 0.0078,
    Z = 7.3845
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -5.6189,
  Y = 0.0078,
  Z = 1.1069
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.1938,
  Y = 0.0078,
  Z = 3.7214
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -5.4758,
  Y = 0.0078,
  Z = 5.7893
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -7.1594,
  Y = 0.0078,
  Z = 6.9036
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -4.2456,
  Y = 0.0078,
  Z = 6.9036
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 22}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 50}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 10
SetFieldBgmNo(7)
