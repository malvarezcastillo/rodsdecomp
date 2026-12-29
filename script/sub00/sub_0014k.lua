local local1 = 17
if CheckGameFlag(534) == true and CheckGameFlag(512) == true and GetItemNum(1, local1) >= 1 then
  ChangeScript("/script/sub00/sub_0014f.lbn")
  return
elseif CheckGameFlag(512) == true and GetItemNum(1, local1) == 0 then
  ChangeScript("/script/sub00/sub_0014e.lbn")
  return
elseif CheckGameFlag(534) == true then
  ChangeScript("/script/sub00/sub_0014e.lbn")
  return
else
  ChangeScript("/script/sub00/sub_0014d.lbn")
  return
end
