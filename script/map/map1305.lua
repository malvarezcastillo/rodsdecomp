local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -6.15
MapInfo.Camera.Z0 = -6.3
MapInfo.Camera.X1 = 0.2
MapInfo.Camera.Z1 = -0.3
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6,
  Y0 = -2,
  Z0 = -6.2,
  X1 = 0,
  Y1 = 2,
  Z1 = -6.4,
  Action = 0,
  MapType = 13,
  MapNo = 1,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -6.2,
  Y0 = -2,
  Z0 = -6,
  X1 = -6.4,
  Y1 = 2,
  Z1 = 0,
  Action = 0,
  MapType = 13,
  MapNo = 4,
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
if CheckGameFlag(102) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1305.lbn",
    X = -1.46606,
    Y = 0.0078,
    Z = -2.40112
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -3.6235,
  Y = 0.0078,
  Z = -3.0889
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2.0994,
  Y = 0.0078,
  Z = -3.3984
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -1.0654,
  Y = 0.0078,
  Z = -3.0225
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -0.751,
  Y = 0.0078,
  Z = -5.2749
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 26}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 29}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 33}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 3
SetFieldBgmNo(5)
